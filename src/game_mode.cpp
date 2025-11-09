#include "game_mode.h"

#include <multiplayer/multiplayer_client.h>
#include <multiplayer/multiplayer_server.hpp>

#include "multiplayer.h"

namespace chessdash {
void GameMode::reset() {
#if MANGL_MULTIPLAYER
    delete client;
    delete server;
#endif

    resetContext();
}


void GameMode::unPackInfoIntoMode(Zchess* info) {
#if MANGL_MULTIPLAYER
    auto myKey = client->getPlayerKey();
    if (info->playersArr[0].playerId == myKey) {
        own = info->playersArr[0];
        opponent = info->playersArr[1];
    } else {
        own = info->playersArr[1];
        opponent = info->playersArr[0];
    }
    isDashMode = info->isDashMode;
    activePlayerId_ = myKey;
    pieces = info->pieces;
    randPiecesContainer = info->randomPieceQueue;
#endif
}

PointI
GameMode::gameModeConvertPiecePosition(mangl::PointI position, bool blackRandomPiecesPutting) {
    PointI newPos{};
    if (blackRandomPiecesPutting) {
        newPos = {position.x * -1 + 9, position.y};
    } else {
        newPos = {position.x * -1 + 9, position.y * -1 + 9};
    }

    return newPos;
}

void GameMode::gameModeShowPiece(
    int vectorPos, PieceStatus status, PieceType type, PlayerColor color, mangl::PointI position,
    bool isMakePosConversation
) {
    auto& piece = pieces[vectorPos];
    piece.type = type;
    piece.status = status;

  
    piece.pos = {position.x, position.y};

    piece.color = color;
}

void GameMode::loadLevel() {

    auto lm = LevelsManager::instance();
    lm->load();

    if (opponent.status == PlayerStatus::User)
        return;

    if (formationIdx < 0)
        formationIdx = M::random.indexInt(lm->package_.level.size());
    genLevelInfo_ = &lm->getFormation(formationIdx);
    randLevelName_ = genLevelInfo_->levelName;


    if (genLevelInfo_->formation.blackFormationFigures.empty() &&
        !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        pieces.resize(genLevelInfo_->formation.whiteFormationFigures.size() * 2);
    } else if (!genLevelInfo_->formation.blackFormationFigures.empty() &&
               !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        pieces.resize(
            genLevelInfo_->formation.whiteFormationFigures.size() +
            genLevelInfo_->formation.blackFormationFigures.size()
        );
    } else {
        pieces.resize(2); 
    }


    auto preparingRandomPieces =
        [this](Zchess::PiecesContainer& group, PieceType type, PointI relativePos, int queueG) {
            auto scene = App::getScene();

            auto& piece = group.emplace_back();
            piece.queueG = queueG;
            piece.type = type;
            piece.relativePos = {relativePos.x, relativePos.y};
            piece.allowedCellPrim.resize(32);
            piece.activeCellPrim = scene->newPrim(M::Hidden);
            for (auto& allowedCellP: piece.allowedCellPrim) {
                allowedCellP = scene->newPrim(M::Hidden);
            }
        };


    if (!genLevelInfo_->randGroup.empty()) {
        for (auto& figure: genLevelInfo_->randGroup) {
            for (auto& fig: figure) {
                auto& group = randomPieceQueue.emplace_back();

                for (auto& f: fig) {
                    preparingRandomPieces(group, (PieceType)f.type, f.relativePos, f.queueGroup);
                }
            }
        }
    }


    randPiecesContainer = randomPieceQueue;


    if (genLevelInfo_->formation.blackFormationFigures.empty() &&
        !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        int idx = 2;
        for (auto& sfWhite: genLevelInfo_->formation.whiteFormationFigures) {
            if (sfWhite.type == FormationYamlPiece::PieceType::King) {
                gameModeShowPiece(
                    0, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos
                );
            } else {
                gameModeShowPiece(
                    idx, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos
                );
                idx++;
            }
        }

        for (auto& sfBlack: genLevelInfo_->formation.whiteFormationFigures) {
            if (sfBlack.type == FormationYamlPiece::PieceType::King) {
                gameModeShowPiece(
                    1, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, 9 - sfBlack.formationPos.y}
                );
            } else {
                gameModeShowPiece(
                    idx, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, 9 - sfBlack.formationPos.y}
                );
                idx++;
            }
        }
    }


    if (!genLevelInfo_->formation.blackFormationFigures.empty() &&
        !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        int idx = 2;
        for (auto& sfWhite: genLevelInfo_->formation.whiteFormationFigures) {
            if (sfWhite.type == FormationYamlPiece::PieceType::King) {
                gameModeShowPiece(
                    0, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos
                );
            } else {
                gameModeShowPiece(
                    idx, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos
                );
                idx++;
            }
        }

        for (auto& sfBlack: genLevelInfo_->formation.blackFormationFigures) {
            if (sfBlack.type == FormationYamlPiece::PieceType::King) {
                gameModeShowPiece(
                    1, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, sfBlack.formationPos.y}, true
                );
            } else {
                gameModeShowPiece(
                    idx, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, sfBlack.formationPos.y}, true
                );
                idx++;
            }
        }
    }
}


void GameMode::selectPlayerColor(int index) {
    using enum PlayerColor;

    switch (index) {
    case 0: own.color = White; break;
    case 1: own.color = (M::random.index(2) == 0) ? Black : White; break;
    case 2: own.color = Black; break;
    default: break;
    }

    opponent.color = own.color == Black ? White : Black;
}

void GameMode::selectGameTime(const ChessTimeInfo& ti) {
    own.second = ti.seconds;
    // own.minute = own.second / 60;
    own.increase = ti.increase;

    opponent.second = own.second;
    opponent.increase = own.increase;
}


EngineDifficultyContainer engineDifficulties_ = {
    {.dumbSkip = 1, .depth = 1},
    {.dumbSkip = 2, .depth = 1},
    {.dumbSkip = 3, .depth = 1},
    {.depth = 1},
    {.depth = 2},

    {.depth = 3},
    {.depth = 4},
    {.depth = 6},
    {.depth = 8},
    {.depth = 10},
};

std::vector<String> buildEngineDifficultiesLabels(const EngineDifficultyContainer& edv) {
    std::vector<String> labels;
    int labelInt = 1;
    for (auto& ed: edv) {
        labels.push_back(std::to_string(labelInt++));
    }
    return labels;
}


} // namespace chessdash
