#include "game_screen.h"
#include "gui.h"
#include "./zchess/levels_manager.h"
#include "./game_layout.h"
#include "../multiplayer_screen.h"
#include "../game_mode.h"

namespace chessdash {

void GameScreen::movePiece(
    Piece& piece, PointI clickedPos, char transformedFigureType, bool openTransformedPawnDialog
) {
    if(mode->isSolverMode){
        obj.color = piece.color;
        moveColorStatus_ = piece.color;
    }

    auto mode = GameMode::instance();
    if(mode->isDashMode && mode->opponent.status == PlayerStatus::User){
        if(dashModeOwnMissedMoves_ != 0){
            for (auto& cell: game.board.cells) {
                if(cell.isEndCell && !cell.isStartCell){
                    cell.isStartCell = true;
                    cell.isActiveCell = true;
                    cell.backgroundPrim->setBox(cell.rect)->setColor(Gui::theme.chessBoardActiveSquareColor);
                    continue;
                }

                if(mode->isDashMode && cell.pos.x + 1 == piece.pos.x && cell.pos.y + 1 == piece.pos.y) {
                    cell.isStartCell = true;
                    cell.isActiveCell = true;

                    cell.backgroundPrim->setBox(cell.rect)->setColor(Gui::theme.chessBoardActiveSquareColor);
                    continue;
                }

                if (cell.isStartCell || (cell.isActiveCell && piece.color == cell.activeColor)) {
                    cell.backgroundPrim->setBox(cell.rect)->setColor(cell.cellColor);
                    cell.isActiveCell = false;
                    cell.isStartCell = false;
                    cell.activeColor = PlayerColor::Unknown;
                    cell.isPremoveCell = false;
                }
            }
        }
    }
    transformedPawnStartPos_ = {};

    if (selectScreenStatus_) {
        return;
    }

    if (piece.color != mode->own.color && mode->opponent.status == PlayerStatus::User &&
        activePlayerId_ == mode->own.playerId) {
        return;
    }

    if (mode->tutorialMode) {
        obj.color = piece.color;
        moveColorStatus_ = piece.color;
    }

    if (piece.color == PlayerColor::White && moveColorStatus_ == PlayerColor::Black) {
        if ((mode->opponent.status == PlayerStatus::OneDevice && !mode->isDashMode) &&
            obj.color != moveColorStatus_)
            return;

        preparingOnePiecePremove(piece, clickedPos);
        return;
    }

    if (piece.color == PlayerColor::Black && moveColorStatus_ == PlayerColor::White) {
        if ((mode->opponent.status == PlayerStatus::OneDevice && !mode->isDashMode) &&
            obj.color != moveColorStatus_)
            return;

        preparingOnePiecePremove(piece, clickedPos);
        return;
    }

    int add = 0;

    if (!piece.possibleSteps.empty()) {
        if (isCheck_ && piece.type != PieceType::King && premoveCheckMyKing_ && mode->opponent.status == PlayerStatus::User) {
            bool isItPossibleMove = false;
            bool checkStat = isCheck_;
            PointI beginPos = piece.pos;
            for(auto& possibleStep : piece.possibleSteps){
                if(possibleStep == clickedPos){
                    piece.pos = possibleStep;
                    isItPossibleMove = true;
                    break;
                }
            }
            if(isItPossibleMove){
                for(auto& p : game.pieces){
                    allowedCell(p);
                }
                checkFinder(true, true);
            }

            piece.pos = beginPos;
            if(isItPossibleMove) {
                for (auto& p: game.pieces) {
                    allowedCell(p);
                }
            }

            if(isPremoveTransformedPawn_ && transformedFigureType){
                if(eatenFigureFromPremovedTrasnformedPawn_){
                    eatenFigureFromPremovedTrasnformedPawn_->pos = eatenFigureFromPremovedTrasnformedPawnPos_;
                    allowedCell(piece);
                    allowedCell(piece, true);
                }
            }else{
                allowedCell(piece, true);
            }

            isCheck_ = checkStat;
        }else {
            if(isPremoveTransformedPawn_ && transformedFigureType){
                if(eatenFigureFromPremovedTrasnformedPawn_){
                    eatenFigureFromPremovedTrasnformedPawn_->pos = eatenFigureFromPremovedTrasnformedPawnPos_;
                    allowedCell(piece);
                }
            }else{
                allowedCell(piece);
            }
        }
        for (auto& ps: piece.possibleSteps) {
            if (ps == clickedPos)
                add++;
        }
        if (mode->opponent.status != PlayerStatus::StockFish) {
            if (add == 0) {
                isNotAllowedToDoPremove_ = true;
                return;
            }
        }
    }

    movesCountStatus_ = movesCount_;

    PointI startPos = piece.pos;
    if ((movesCount_ + 1) % 2 == 0) {
        movesWithoutEating_++;
    }

    if (piece.type == PieceType::King) {
        for (auto& p: game.pieces) {
            if (p.type != PieceType::King && piece.color != p.color && clickedPos.x == p.pos.x &&
                clickedPos.y == p.pos.y &&
                (clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1 ||
                 clickedPos.x == piece.pos.x) &&
                (clickedPos.y == piece.pos.y + 1 || clickedPos.y == piece.pos.y - 1 ||
                 clickedPos.y == piece.pos.y)) {

                eatPiecesFunc(p);
                dashModeEatenKingGameOver(piece, clickedPos);

                if (isCheck_) {
                    isCheck_ = false;
                    isDoubleCheck_ = false;
                }

                break;
            }
            if (p.type == PieceType::King && piece.color != p.color &&
                (clickedPos.x + 1 == p.pos.x || clickedPos.x - 1 == p.pos.x ||
                 clickedPos.x == p.pos.x) &&
                (clickedPos.y + 1 == p.pos.y || clickedPos.y - 1 == p.pos.y ||
                 clickedPos.y == p.pos.y)) {
                return;
            }

            if ((clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1 ||
                 clickedPos.x == piece.pos.x) &&
                (clickedPos.y == piece.pos.y + 1 || clickedPos.y == piece.pos.y - 1 ||
                 clickedPos.y == piece.pos.y) &&
                clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color == piece.color) {

                return;
            }
        }
        if ((clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1 ||
             clickedPos.x == piece.pos.x) &&
            (clickedPos.y == piece.pos.y + 1 || clickedPos.y == piece.pos.y - 1 ||
             clickedPos.y == piece.pos.y)) {

            movePieceTexture(piece, clickedPos);

            char a = piece.pos.x - 1 + 'a';
            char b = piece.pos.y + '1' - 1;

            piece.pos = {clickedPos.x, clickedPos.y};

            char c = clickedPos.x - 1 + 'a';
            char d = clickedPos.y + '1' - 1;

            auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
            pieceMove_ = cmdstring;

            if (isCheck_) {
                isCheck_ = false;
                isDoubleCheck_ = false;
            }
        } else {
            return;
        }
    }

    if (piece.type == PieceType::Rook) {
        int adder = 0;

        if (clickedPos.x != piece.pos.x && clickedPos.y != piece.pos.y) {
            return;
        }

        for (auto& p: game.pieces) {
            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y &&
                p.status == PieceStatus::OnBoard && p.color != piece.color) {

                eatPiecesFunc(p);
                dashModeEatenKingGameOver(piece, clickedPos);

                break;
            }
            if (clickedPos.x > piece.pos.x) {
                for (int i = piece.pos.x + 1; i <= clickedPos.x; ++i) {
                    if (p.pos.x == i && p.pos.y == clickedPos.y &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            } else {
                for (int i = piece.pos.x - 1; i >= clickedPos.x; --i) {
                    if (p.pos.x == i && p.pos.y == clickedPos.y &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            }

            if (clickedPos.y > piece.pos.y) {
                for (int i = piece.pos.y + 1; i <= clickedPos.y; ++i) {
                    if (p.pos.y == i && p.pos.x == clickedPos.x &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            } else {
                for (int i = piece.pos.y - 1; i >= clickedPos.y; --i) {
                    if (p.pos.y == i && p.pos.x == clickedPos.x &&
                        p.status == PieceStatus::OnBoard) {
                            adder++;
                    }
                }
            }
        }

        if (adder == 0) {
            movePieceTexture(piece, clickedPos);

            char a = piece.pos.x - 1 + 'a';
            char b = piece.pos.y + '1' - 1;

            piece.pos = {clickedPos.x, clickedPos.y};

            char c = clickedPos.x - 1 + 'a';
            char d = clickedPos.y + '1' - 1;

            auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
            MDebugFunc("cmdstring %s", cmdstring);
            pieceMove_ = cmdstring;
        }
    }

    if (piece.type == PieceType::Bishop) {
        int adder = 0;

        if (abs(clickedPos.x - piece.pos.x) != abs(clickedPos.y - piece.pos.y)) {
            return;
        }

        for (auto& p: game.pieces) {
            if (p.pos.x == clickedPos.x && p.pos.y == clickedPos.y &&
                p.status == PieceStatus::OnBoard && p.color != piece.color) {

                eatPiecesFunc(p);
                dashModeEatenKingGameOver(piece, clickedPos);

                break;
            }

            if (clickedPos.x > piece.pos.x && clickedPos.y > piece.pos.y) {
                for (int i = piece.pos.x + 1; i <= clickedPos.x; ++i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y + (i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }

            if (clickedPos.x > piece.pos.x && clickedPos.y < piece.pos.y) {
                for (int i = piece.pos.x + 1; i <= clickedPos.x; ++i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y - (i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }

            if (clickedPos.x < piece.pos.x && clickedPos.y > piece.pos.y) {
                for (int i = piece.pos.x - 1; i >= clickedPos.x; --i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y + abs(i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }

            if (clickedPos.x < piece.pos.x && clickedPos.y < piece.pos.y) {
                for (int i = piece.pos.x - 1; i >= clickedPos.x; --i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y - abs(i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }
        }
        if (adder == 0) {
            movePieceTexture(piece, clickedPos);

            char a = piece.pos.x - 1 + 'a';
            char b = piece.pos.y + '1' - 1;

            piece.pos = {clickedPos.x, clickedPos.y};

            char c = clickedPos.x - 1 + 'a';
            char d = clickedPos.y + '1' - 1;

            auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
            pieceMove_ = cmdstring;
        }
    }

    if (piece.type == PieceType::Knight) {
        int adder = 0;

        if ((clickedPos.x == piece.pos.x + 1 &&
             (clickedPos.y == piece.pos.y + 2 || clickedPos.y == piece.pos.y - 2)) ||
            (clickedPos.x == piece.pos.x - 1 &&
             (clickedPos.y == piece.pos.y + 2 || clickedPos.y == piece.pos.y - 2)) ||
            (clickedPos.x == piece.pos.x + 2 &&
             (clickedPos.y == piece.pos.y + 1 || clickedPos.y == piece.pos.y - 1)) ||
            (clickedPos.x == piece.pos.x - 2 &&
             (clickedPos.y == piece.pos.y + 1 || clickedPos.y == piece.pos.y - 1))) {
            for (auto& p: game.pieces) {
                if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color != piece.color &&
                    p.status == PieceStatus::OnBoard) {

                    eatPiecesFunc(p);
                    dashModeEatenKingGameOver(piece, clickedPos);

                    break;
                }

                if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color == piece.color &&
                    p.status == PieceStatus::OnBoard) {
                    adder++;
                }
            }

            if (adder == 0) {
                movePieceTexture(piece, clickedPos);

                char a = piece.pos.x - 1 + 'a';
                char b = piece.pos.y + '1' - 1;

                piece.pos = {clickedPos.x, clickedPos.y};

                char c = clickedPos.x - 1 + 'a';
                char d = clickedPos.y + '1' - 1;

                auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
                pieceMove_ = cmdstring;
            }
        }
    }

    if (piece.type == PieceType::Queen) {
        int adder = 0;

        if ((clickedPos.x != piece.pos.x && clickedPos.y != piece.pos.y) &&
            abs(clickedPos.x - piece.pos.x) != abs(clickedPos.y - piece.pos.y)) {
            return;
        }

        for (auto& p: game.pieces) {
            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color != piece.color &&
                p.status == PieceStatus::OnBoard) {

                eatPiecesFunc(p);
                dashModeEatenKingGameOver(piece, clickedPos);
                break;
            }

            if (clickedPos.x > piece.pos.x && clickedPos.y == piece.pos.y) {
                for (int i = piece.pos.x + 1; i <= clickedPos.x; ++i) {
                    if (p.pos.x == i && p.pos.y == clickedPos.y &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            }
            if (clickedPos.x < piece.pos.x && clickedPos.y == piece.pos.y) {
                for (int i = piece.pos.x - 1; i >= clickedPos.x; --i) {
                    if (p.pos.x == i && p.pos.y == clickedPos.y &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            }

            if (clickedPos.y > piece.pos.y && clickedPos.x == piece.pos.x) {
                for (int i = piece.pos.y + 1; i <= clickedPos.y; ++i) {
                    if (p.pos.y == i && p.pos.x == clickedPos.x &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            }
            if (clickedPos.y < piece.pos.y && clickedPos.x == piece.pos.x) {
                for (int i = piece.pos.y - 1; i >= clickedPos.y; --i) {
                    if (p.pos.y == i && p.pos.x == clickedPos.x &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                    }
                }
            }

            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color == piece.color &&
                p.status == PieceStatus::OnBoard) {
                adder++;
                break;
            }

            if (clickedPos.x > piece.pos.x && clickedPos.y > piece.pos.y) {
                for (int i = piece.pos.x + 1; i <= clickedPos.x; ++i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y + (i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }

            if (clickedPos.x > piece.pos.x && clickedPos.y < piece.pos.y) {
                for (int i = piece.pos.x + 1; i <= clickedPos.x; ++i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y - (i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }

            if (clickedPos.x < piece.pos.x && clickedPos.y > piece.pos.y) {
                for (int i = piece.pos.x - 1; i >= clickedPos.x; --i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y + abs(i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }

            if (clickedPos.x < piece.pos.x && clickedPos.y < piece.pos.y) {
                for (int i = piece.pos.x - 1; i >= clickedPos.x; --i) {
                    if (p.pos.x == i && p.pos.y == piece.pos.y - abs(i - piece.pos.x) &&
                        p.status == PieceStatus::OnBoard) {
                        adder++;
                        break;
                    }
                }
            }
        }

        if (adder == 0) {
            movePieceTexture(piece, clickedPos);

            char a = piece.pos.x - 1 + 'a';
            char b = piece.pos.y + '1' - 1;

            piece.pos = {clickedPos.x, clickedPos.y};

            char c = clickedPos.x - 1 + 'a';
            char d = clickedPos.y + '1' - 1;

            auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
            pieceMove_ = cmdstring;
        } else {
            return;
        }
    }

    if (piece.type == PieceType::Pawn) {
        transformedPawnStartPos_ = piece.pos;

        int adder = 0;

        if (piece.pos.y == (piece.color == mode->own.color ? 2 : 7) &&
            (clickedPos.y != piece.pos.y + (piece.color == mode->own.color ? 2 : -2)) &&
            (clickedPos.y != piece.pos.y + (piece.color == mode->own.color ? 1 : -1))) {
            return;
        } else if (piece.pos.y != (piece.color == mode->own.color ? 2 : 7) &&
                   clickedPos.x == piece.pos.x &&
                   clickedPos.y != piece.pos.y + (piece.color == mode->own.color ? 1 : -1)) {
            return;
        }
        if ((clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1) &&
            clickedPos.y == piece.pos.y)
            return;

        switch (transformedFigureType) {
        case 'Q':
        case 'q': piece.updateType(PieceType::Queen); break;
        case 'R':
        case 'r': piece.updateType(PieceType::Rook); break;
        case 'B':
        case 'b': piece.updateType(PieceType::Bishop); break;
        case 'N':
        case 'n': piece.updateType(PieceType::Knight); break;
        default: break;
        }

        for (auto& p: game.pieces) {
            if (clickedPos.x != piece.pos.x + 1 && clickedPos.x != piece.pos.x - 1 &&
                clickedPos.x != piece.pos.x) {
                return;
            }
            if ((clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1) &&
                clickedPos.y == piece.pos.y + (piece.color == mode->own.color ? 2 : -2)) {
                break;
            }
            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && clickedPos.x == piece.pos.x &&
                clickedPos.y == piece.pos.y + (piece.color == mode->own.color ? 1 : -1) &&
                p.status == PieceStatus::OnBoard) {
                return;
            }
            if (twoMoveOpponentPawn_.movedPos.x != 0 && twoMoveOpponentPawn_.movedPos.y != 0) {
                for (auto& possStep: piece.attackFields) {
                    if (clickedPos == possStep && clickedPos.x == twoMoveOpponentPawn_.movedPos.x &&
                        p.pos == twoMoveOpponentPawn_.movedPos &&
                        p.status == PieceStatus::OnBoard) {

                        eatPiecesFunc(p);
                        dashModeEatenKingGameOver(piece, clickedPos);

                        adder++;

                        movePieceTexture(piece, clickedPos);

                        char a = piece.pos.x - 1 + 'a';
                        char b = piece.pos.y + '1' - 1;

                        piece.pos = {clickedPos.x, clickedPos.y};

                        char c = clickedPos.x - 1 + 'a';
                        char d = clickedPos.y + '1' - 1;

                        auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
                        pieceMove_ = cmdstring;

                        break;
                    }
                }
            }

            if (clickedPos.x == piece.pos.x &&
                (clickedPos.y ==
                 piece.pos.y +
                     ((piece.color == mode->own.color ? 1 : -1) ||
                      clickedPos.y == piece.pos.y + (piece.color == mode->own.color ? 2 : -2)))) {

                adder++;
            }
            if ((clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1) &&
                clickedPos.y == piece.pos.y + (piece.color == mode->own.color ? 1 : -1)) {

                if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y &&
                    p.status == PieceStatus::OnBoard && p.color != piece.color) {
                    if ((clickedPos.y != 8 && clickedPos.y != 1) || isPremoveTransformedPawnEatenOppFigure_ ||
                        packetReceivedEatenKingDashMode_ || packetReceivedEatenPiece_ || mode->isSolverMode) {
                        packetReceivedEatenKingDashMode_ = false;
                        packetReceivedEatenPiece_ = false;

                        eatPiecesFunc(p);
                        dashModeEatenKingGameOver(piece, clickedPos);

                        if(isPremoveTransformedPawnEatenOppFigure_){
                            eatenFigureByTransformedPawn_ = &p;
                        }

                        adder++;
                    } else {
                        eatenFigureByTransformedPawn_ = &p;
                        adder++;
                    }

                    if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId &&
                        eatenFigureByTransformedPawn_) {
                        for (auto& secondBoardP: game.secondBoardPieces) {
                            if (secondBoardP.pos == piece.pos) {
                                movePieceTexture(secondBoardP, clickedPos, false, false, true);
                            }
                            if (secondBoardP.pos == eatenFigureByTransformedPawn_->pos) {
                                eatenFigureByTransformedPawn_ = &secondBoardP;
                            }
                        }
                    } else {
                        movePieceTexture(piece, clickedPos);
                    }

                    char a = piece.pos.x - 1 + 'a';
                    char b = piece.pos.y + '1' - 1;

                    if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId &&
                        eatenFigureByTransformedPawn_) {
                        for (auto& secondBoardP: game.secondBoardPieces) {
                            if (secondBoardP.pos == piece.pos) {
                                secondBoardP.pos = {clickedPos.x, clickedPos.y};
                                secondBoardTransformedPawn_ = &secondBoardP;
                            }
                        }
                    } else {
                        piece.pos = {clickedPos.x, clickedPos.y};
                    }

                    char c = clickedPos.x - 1 + 'a';
                    char d = clickedPos.y + '1' - 1;

                    auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
                    pieceMove_ = cmdstring;

                    break;
                }
            } else {
                adder++;
                if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId &&
                    (clickedPos.y == 1 || clickedPos.y == 8)) {
                    for (auto& secondBoardP: game.secondBoardPieces) {
                        if (secondBoardP.pos == piece.pos) {
                            secondBoardP.pos = {clickedPos.x, clickedPos.y};
                            secondBoardTransformedPawn_ = &secondBoardP;
                        }
                    }
                } else {
                    piece.pos = {clickedPos.x, clickedPos.y};
                }
                break;
            }
        }

        if (adder != 0) {
            if (openTransformedPawnDialog) {
                int transformedPos = 0;

                if (activePlayerId_ == mode->own.playerId) {
                    transformedPos = 8;
                } else {
                    transformedPos = 1;
                }

                if (transformedPos != 0
                        ? clickedPos.y == transformedPos
                        : clickedPos.y == (piece.color == mode->own.color ? 8 : 1)) {
                    if (piece.color == (transformedPos != 0 ? (activePlayerId_ == mode->own.playerId
                                                                   ? mode->own.color
                                                                   : mode->opponent.color)
                                                            : mode->own.color
                                       )) {
                        if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId &&
                            (secondBoardTransformedPawn_->pos.y == 1 ||
                             secondBoardTransformedPawn_->pos.y == 8)) {
                            transformedPawn_ = secondBoardTransformedPawn_;
                        } else {
                            transformedPawn_ = &piece;
                        }

                        if (mode->opponent.status != PlayerStatus::StockFish ||
                            (mode->opponent.status == PlayerStatus::StockFish &&
                             activePlayerId_ != mode->opponent.playerId)) {
                            if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId) {
                                for (auto& secondBoardP: game.secondBoardPieces) {
                                    if ((eatenFigureByTransformedPawn_
                                             ? (secondBoardP.pos.y ==
                                                eatenFigureByTransformedPawn_->pos.y)
                                             : (secondBoardP.pos.y == 1 || secondBoardP.pos.y == 8)
                                        ) &&
                                        secondBoardP.type == PieceType::Pawn) {
                                        game.selectPieceDialog_
                                            ->setPos(
                                                {game.secondBoard.rect.x +
                                                     secondBoardP.pos.x * layout.cellSize -
                                                     layout.cellSize -
                                                     layout.selectPieceDialogPos.x,
                                                 game.secondBoard.rect.y +
                                                     secondBoardP.pos.y * layout.cellSize -
                                                     (layout.cellSize *
                                                      (secondBoardP.pos.y == 8 ? 4 : 1)) -
                                                     layout.selectPieceDialogPos.y}
                                            )
                                            ->setVisible(true);

                                        for (auto& pSel: game.selectPiece) {
                                            if (pSel.color != secondBoardP.color)
                                                continue;
                                            pSel.pos.x = secondBoardP.pos.x;
                                            pSel.pos.y = secondBoardP.pos.y -
                                                         (secondBoardP.pos.y - pSel.pos.y);
                                            movePieceTexture(pSel, pSel.pos, false, false, true);
                                            pSel.prim->setVisible(true);
                                            if (activePlayerId_ == mode->opponent.playerId) {
                                                flipPiecesSpecificWay(pSel, FlipDirection::Vert, true);
                                            }
                                        }
                                    }
                                }
                            } else {
                                game.selectPieceDialog_
                                    ->setPos(
                                        {game.board.rect.x + piece.pos.x * layout.cellSize -
                                             layout.cellSize - layout.selectPieceDialogPos.x,
                                         game.board.rect.y + piece.pos.y * layout.cellSize -
                                             (layout.cellSize * (piece.pos.y == 8 ? 4 : 1)) -
                                             layout.selectPieceDialogPos.y}
                                    )
                                    ->setVisible(true);

                                for (auto& pSel: game.selectPiece) {
                                    if (pSel.color != piece.color)
                                        continue;
                                    pSel.pos.x = piece.pos.x;
                                    pSel.pos.y = piece.pos.y - (piece.pos.y - pSel.pos.y);
                                    movePieceTexture(pSel, pSel.pos);
                                    pSel.prim->setVisible(true);
                                    if (activePlayerId_ == mode->opponent.playerId) {
                                        flipPiecesSpecificWay(pSel, FlipDirection::Vert, true);
                                    }
                                }
                            }
                            selectScreenStatus_ = true;
                            if(isPremoveTransformedPawn_ && transformedFigureType && eatenFigureFromPremovedTrasnformedPawn_){
                                selectScreenStatus_ = false;
                                eatPiecesFunc(*eatenFigureFromPremovedTrasnformedPawn_);
                                game.selectPieceDialog_->setVisible(false);
                                for (auto& pSel: game.selectPiece) {
                                    pSel.prim->setVisible(false);
                                }
                            }
                        }
                    }
                }
            }

            if (mode->opponent.status == PlayerStatus::StockFish &&
                activePlayerId_ == mode->opponent.playerId) {
                for (auto& p: game.pieces) {
                    if (p.pos == clickedPos && p.color != piece.color) {
                        eatPiecesFunc(p);
                        dashModeEatenKingGameOver(piece, clickedPos);
                    }
                }

                piece.updateType(piece.type);
            }

            if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId &&
                transformedPawn_) {
                for (auto& secondBoardP: game.secondBoardPieces) {
                    if (secondBoardP.pos == transformedPawnStartPos_) {
                        movePieceTexture(secondBoardP, clickedPos, false, false, true);
                    }
                }
            } else {
                movePieceTexture(piece, clickedPos);
            }

            if (clickedPos.y ==
                    transformedPawnStartPos_.y + (piece.color == mode->own.color ? 2 : -2) &&
                transformedPawnStartPos_.y == (piece.color == mode->own.color ? 2 : 7)) {
                char g = clickedPos.x - 1 + 'a';
                char h = (clickedPos.y + (piece.color == mode->own.color ? -1 : +1)) + '1' - 1;
                auto twoMove = apl::fmt("%c%c", g, h);

                twoMovePawn_ = twoMove;
                twoMoveOpponentPawn_.movedPos = clickedPos;
                twoMoveOpponentPawn_.movedCountStep = movesCount_;
            };

            char a = piece.pos.x - 1 + 'a';
            char b = piece.pos.y + '1' - 1;

            if (mode->isDoubleBoard && activePlayerId_ == mode->opponent.playerId &&
                (clickedPos.y == 1 || clickedPos.y == 8)) {
                for (auto& secondBoardP: game.secondBoardPieces) {
                    if (secondBoardP.pos == piece.pos) {
                        secondBoardP.pos = {clickedPos.x, clickedPos.y};
                    }
                }
            } else {
                piece.pos = {clickedPos.x, clickedPos.y};
            }

            char c = static_cast<char>(clickedPos.x - 1 + 'a');
            char d = static_cast<char>(clickedPos.y + '1' - 1);

            auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
            MDebugFunc("cmdstring %s", cmdstring);

            pieceMove_ = cmdstring;
        }
    }

    if (!transformedPawn_ || (mode->opponent.status == PlayerStatus::StockFish &&
                              activePlayerId_ == mode->opponent.playerId)) {
        if (mode->opponent.status == PlayerStatus::StockFish &&
            activePlayerId_ == mode->opponent.playerId) {
            transformedPawn_ = nullptr;
        }
        afterMoveCheckings(startPos, clickedPos, piece);
    }
}

} // namespace chessdash
