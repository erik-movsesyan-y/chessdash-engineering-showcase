#include <mangl/network.h>
#include <mangl/framework.h>

#include <apeal/cmdline.hpp>
#include <apeal/console.hpp>

#include <chessdash_types.h>
#include <game_mode.h>

#include <stdexcept>
#include <iostream>

#include <chrono>
#include <thread>
#include "game_screen.h"

namespace chessdash {


String optLevelTag = "m_watermelon_11";
auto humanImitation = false;
auto pseudoRandomGeneratorSeed = 1;
auto maxPiecesCount = 400;
auto solvingDepth = 5;

GameScreen* gameScreen_ = new GameScreen;
GeneralFormationInfo* genLevelInfo_{};
std::string firstMove = "white";

struct PieceYaml {
    PieceType type{PieceType::Unknown};
    char changeToType{};
    PieceStatus status{PieceStatus::Unknown};
    PlayerColor color{PlayerColor::Unknown};
    PointI startPos{}; 
    PointI endPos{};   
    PointI relativePos{};


    int queueG{};
};
std::vector<PieceYaml> piecesYaml{};

static void startEngine();

static void writeFile() {
    auto mode = GameMode::instance();

    auto length = gameScreen_->game.pieces.size();


    apl::FileWriteFormat levelFile;
    std::string levelName;
    StrView levelName1 = "ex";
    StrView levelName2 = "ex";
    std::string levelName3String = "r" + std::to_string(pseudoRandomGeneratorSeed);


    levelFile.open("demo_level_ex.yaml");

    int i = 0;
    levelFile.writeln("levels:");
    levelFile.writeln(" -");
    levelFile.writeln("     name: Level1");
    levelFile.writeln("     type: demo");

    levelFile.writeln("     formation:");

    std::vector<std::string> onBoardStartPieces{};

    for (auto& startOnBoardPiece: genLevelInfo_->formation.whiteFormationFigures) {
        std::string startPieceInfo{};
        switch ((PieceType)startOnBoardPiece.type) {
        case PieceType::Unknown: break;
        case PieceType::King: {

            startPieceInfo = "[k, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                             std::to_string(startOnBoardPiece.formationPos.y) + "]";
            onBoardStartPieces.push_back(startPieceInfo);
            break;
        }
        case PieceType::Queen: {
            startPieceInfo = "[q, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                             std::to_string(startOnBoardPiece.formationPos.y) + "]";
            onBoardStartPieces.push_back(startPieceInfo);
            break;
        }
        case PieceType::Rook: {
            startPieceInfo = "[r, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                             std::to_string(startOnBoardPiece.formationPos.y) + "]";
            onBoardStartPieces.push_back(startPieceInfo);
            break;
        }
        case PieceType::Bishop: {
            startPieceInfo = "[b, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                             std::to_string(startOnBoardPiece.formationPos.y) + "]";
            onBoardStartPieces.push_back(startPieceInfo);
            break;
        }
        case PieceType::Knight: {
            startPieceInfo = "[n, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                             std::to_string(startOnBoardPiece.formationPos.y) + "]";
            onBoardStartPieces.push_back(startPieceInfo);
            break;
        }
        case PieceType::Pawn: {
            startPieceInfo = "[p, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                             std::to_string(startOnBoardPiece.formationPos.y) + "]";
            onBoardStartPieces.push_back(startPieceInfo);
            break;
        }
        default: MDebugTrap(); break;
        }
    }


    levelFile.writeln("      pieces: %s%s%s", "[", apl::join(onBoardStartPieces, ','), "]");


    if (!genLevelInfo_->formation.blackFormationFigures.empty()) {
        i = 0;
        onBoardStartPieces.clear();

        for (auto& startOnBoardPiece: genLevelInfo_->formation.blackFormationFigures) {
            std::string startPieceInfo{};
            switch ((PieceType)startOnBoardPiece.type) {
            case PieceType::Unknown: break;
            case PieceType::King: {

                startPieceInfo = "[k, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                                 std::to_string(startOnBoardPiece.formationPos.y) + "]";
                onBoardStartPieces.push_back(startPieceInfo);
                break;
            }
            case PieceType::Queen: {
                startPieceInfo = "[q, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                                 std::to_string(startOnBoardPiece.formationPos.y) + "]";
                onBoardStartPieces.push_back(startPieceInfo);
                break;
            }
            case PieceType::Rook: {
                startPieceInfo = "[r, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                                 std::to_string(startOnBoardPiece.formationPos.y) + "]";
                onBoardStartPieces.push_back(startPieceInfo);
                break;
            }
            case PieceType::Bishop: {
                startPieceInfo = "[b, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                                 std::to_string(startOnBoardPiece.formationPos.y) + "]";
                onBoardStartPieces.push_back(startPieceInfo);
                break;
            }
            case PieceType::Knight: {
                startPieceInfo = "[n, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                                 std::to_string(startOnBoardPiece.formationPos.y) + "]";
                onBoardStartPieces.push_back(startPieceInfo);
                break;
            }
            case PieceType::Pawn: {
                startPieceInfo = "[p, " + std::to_string(startOnBoardPiece.formationPos.x) + ", " +
                                 std::to_string(startOnBoardPiece.formationPos.y) + "]";
                onBoardStartPieces.push_back(startPieceInfo);
                break;
            }
            default: MDebugTrap(); break;
            }
        }

        levelFile.writeln(
            "      blackPieces: %s%s%s", "[", apl::join(onBoardStartPieces, ','), "]"
        );
    }


    levelFile.writeln("");
    levelFile.writeln("     firstMove: %s", firstMove);
    levelFile.writeln("");


    levelFile.writeln("     moves:");

    for (auto& pieceYaml: piecesYaml) {
        if (pieceYaml.changeToType) {
            levelFile.writeln("         -");
            levelFile.writeln("             type: action");
            levelFile.writeln("                 action:");
            levelFile.writeln("                     figure:");
            if (pieceYaml.color == PlayerColor::White) {
                levelFile.writeln("                       color: white");
            } else {
                levelFile.writeln("                       color: black");
            }
            switch (pieceYaml.type) {
            case PieceType::Unknown: break;
            case PieceType::King: levelFile.writeln("                       type: k"); break;
            case PieceType::Queen: levelFile.writeln("                      type: q"); break;
            case PieceType::Rook: levelFile.writeln("                       type: r"); break;
            case PieceType::Bishop: levelFile.writeln("                     type: b"); break;
            case PieceType::Knight: levelFile.writeln("                     type: n"); break;
            case PieceType::Pawn: levelFile.writeln("                       type: p"); break;
            default: MDebugTrap(); break;
            }

            levelFile.writeln(
                "                       startPos: [%d,%d]", pieceYaml.startPos.x,
                pieceYaml.startPos.y
            );
            levelFile.writeln(
                "                       endPos: [%d,%d]", pieceYaml.endPos.x, pieceYaml.endPos.y
            );

            levelFile.writeln("                     changeTo: %c", pieceYaml.changeToType);
        } else {
            levelFile.writeln("         -");
            levelFile.writeln("             type: figure");
            levelFile.writeln("             figure:");
            if (pieceYaml.color == PlayerColor::White) {
                levelFile.writeln("                 color: white");
            } else {
                levelFile.writeln("                 color: black");
            }
            switch (pieceYaml.type) {
            case PieceType::Unknown: break;
            case PieceType::King: levelFile.writeln("                 type: k"); break;
            case PieceType::Queen: levelFile.writeln("                 type: q"); break;
            case PieceType::Rook: levelFile.writeln("                 type: r"); break;
            case PieceType::Bishop: levelFile.writeln("                 type: b"); break;
            case PieceType::Knight: levelFile.writeln("                 type: n"); break;
            case PieceType::Pawn: levelFile.writeln("                 type: p"); break;
            default: MDebugTrap(); break;
            }

            levelFile.writeln(
                "                 startPos: [%d,%d]", pieceYaml.startPos.x, pieceYaml.startPos.y
            );
            levelFile.writeln(
                "                 endPos: [%d,%d]", pieceYaml.endPos.x, pieceYaml.endPos.y
            );
        }
    }

    levelFile.close();
}


static void movePieceSolver(
    Piece& piece, PointI clickedPos, char transformedFigureType, bool openTransformedPawnDialog
) {
    auto mode = GameMode::instance();


    if (piece.type == PieceType::King) {
        for (auto& p: gameScreen_->game.pieces) {

            if (p.type != PieceType::King && piece.color != p.color && clickedPos.x == p.pos.x &&
                clickedPos.y == p.pos.y &&
                (clickedPos.x == piece.pos.x + 1 || clickedPos.x == piece.pos.x - 1 ||
                 clickedPos.x == piece.pos.x) &&
                (clickedPos.y == piece.pos.y + 1 || clickedPos.y == piece.pos.y - 1 ||
                 clickedPos.y == piece.pos.y)) {

                gameScreen_->eatPiecesFunc(p);

                break;
            }
         
        }

        char a = piece.pos.x - 1 + 'a';
        char b = piece.pos.y + '1' - 1;

        piece.pos = {clickedPos.x, clickedPos.y};

        char c = clickedPos.x - 1 + 'a';
        char d = clickedPos.y + '1' - 1;


        auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
    }

    if (piece.type == PieceType::Rook) {
        int adder = 0;

        for (auto& p: gameScreen_->game.pieces) {
            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y &&
                p.status == PieceStatus::OnBoard && p.color != piece.color) {

                gameScreen_->eatPiecesFunc(p);


                break;
            }


            char a = piece.pos.x - 1 + 'a';
            char b = piece.pos.y + '1' - 1;

            piece.pos = {clickedPos.x, clickedPos.y};

            char c = clickedPos.x - 1 + 'a';
            char d = clickedPos.y + '1' - 1;

            auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);

            MDebugFunc("cmdstring %s", cmdstring);
        }
    }

    if (piece.type == PieceType::Bishop) {

        for (auto& p: gameScreen_->game.pieces) {
            if (p.pos.x == clickedPos.x && p.pos.y == clickedPos.y &&
                p.status == PieceStatus::OnBoard && p.color != piece.color) {

                gameScreen_->eatPiecesFunc(p);

                break;
            }
        }


        char a = piece.pos.x - 1 + 'a';
        char b = piece.pos.y + '1' - 1;

        piece.pos = {clickedPos.x, clickedPos.y};

        char c = clickedPos.x - 1 + 'a';
        char d = clickedPos.y + '1' - 1;


        auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
    }

    if (piece.type == PieceType::Knight) {

        for (auto& p: gameScreen_->game.pieces) {
            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color != piece.color &&
                p.status == PieceStatus::OnBoard) {

                gameScreen_->eatPiecesFunc(p);
                //                    dashModeEatenKingGameOver(piece, clickedPos);
                break;
            }
        }


        char a = piece.pos.x - 1 + 'a';
        char b = piece.pos.y + '1' - 1;

        piece.pos = {clickedPos.x, clickedPos.y};

        char c = clickedPos.x - 1 + 'a';
        char d = clickedPos.y + '1' - 1;


        auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
    }

    if (piece.type == PieceType::Queen) {

        for (auto& p: gameScreen_->game.pieces) {
            if (clickedPos.x == p.pos.x && clickedPos.y == p.pos.y && p.color != piece.color &&
                p.status == PieceStatus::OnBoard) {

                gameScreen_->eatPiecesFunc(p);
                //                dashModeEatenKingGameOver(piece, clickedPos);
                break;
            }
        }

        char a = piece.pos.x - 1 + 'a';
        char b = piece.pos.y + '1' - 1;

        piece.pos = {clickedPos.x, clickedPos.y};

        char c = clickedPos.x - 1 + 'a';
        char d = clickedPos.y + '1' - 1;

        auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
    }

    if (piece.type == PieceType::Pawn) {
        //        transformedPawnStartPos_ = piece.pos;


        int adder = 0;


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


        char a = piece.pos.x - 1 + 'a';
        char b = piece.pos.y + '1' - 1;


        piece.pos = {clickedPos.x, clickedPos.y};

        char c = static_cast<char>(clickedPos.x - 1 + 'a');
        char d = static_cast<char>(clickedPos.y + '1' - 1);


        auto cmdstring = apl::fmt("%c%c%c%c", a, b, c, d);
    }
}

static void afterEngineAnalyzerUpdates(std::string_view analyseString, int stringStatus) {
    auto mode = GameMode::instance();

    auto a = analyseString;
  
    if (stringStatus == 0) {

        PointI answerPosStart{};
        PointI answerPosEnd{};
        char transformedFigure{};

        auto b = apl::parse_std_vector_view_trim(a, ',');

        answerPosStart.x = a[0] - 'a' + 1;
        answerPosStart.y = a[1] - '1' + 1;

        answerPosEnd.x = a[2] - 'a' + 1;
        answerPosEnd.y = a[3] - '1' + 1;

        if (a.size() >= 5) {
            transformedFigure = a[4];
        }

        for (auto& piece: gameScreen_->game.pieces) {
            if (piece.pos == answerPosStart) {
                for (auto& p: gameScreen_->game.pieces) {
                    if (p.pos == answerPosEnd) {
                        p.pos = {0, 0};
                        p.isEaten = true;
                    }
                }
                piece.pos = answerPosEnd;
                piecesYaml.push_back({
                    piece.type,
                    transformedFigure,
                    piece.status,
                    piece.color,
                    answerPosStart,
                    answerPosEnd,
                });

                switch (transformedFigure) {
                case 'Q':
                case 'q': piece.type = PieceType::Queen; break;
                case 'R':
                case 'r': piece.type = PieceType::Rook; break;
                case 'B':
                case 'b': piece.type = PieceType::Bishop; break;
                case 'N':
                case 'n': piece.type = PieceType::Knight; break;
                default: break;
                }
                if (gameScreen_->moveColorStatus_ == PlayerColor::White) {
                    gameScreen_->moveColorStatus_ = PlayerColor::Black;
                } else {
                    gameScreen_->moveColorStatus_ = PlayerColor::White;
                }


                startEngine();
                break;
            }
        }

        auto cmdstring = apl::fmt(
            "%d%d%d%d", answerPosStart.x, answerPosStart.y, answerPosEnd.x, answerPosEnd.y
        );

    
        return;
    }

}


static void pieceInfoFilling(
    int vectorPos, PieceStatus status, PieceType type, PlayerColor color, PointI position,
    bool isMakePosConversation, GameScreen* gameScreen
) {
    auto mode = GameMode::instance();

    auto& piece = gameScreen->game.pieces[vectorPos];
    piece.type = type;
    piece.status = status;

    bool makePosConv = false;
    if (mode->opponent.status == PlayerStatus::User) {
        if (isMakePosConversation) {
            makePosConv = true;
        }
    } else if (mode->own.color == PlayerColor::Black && isMakePosConversation) {
        makePosConv = true;
    }


    if (mode->own.color == PlayerColor::Black && makePosConv) {
        PointI newPos = gameScreen->convertPiecePosition(position);
        piece.pos = newPos;
    } else {
        piece.pos = {position.x, position.y};
    }


    piece.color = color;
   
}

static void startEngine() {
    auto fenCode = gameScreen_->makeFenCode();
    std::cout << fenCode << std::endl;

    std::ofstream temp_file("commands.txt");
    if (!temp_file) {
        std::cerr << "Error opening commands.txt for writing!" << std::endl;
    }

    double T0 = 0.2; 
    double b = 30;    
    int depth = 16;    
    int a = std::pow(b, 16);
    double estimatedTime = 0.5;


    temp_file << "#!/bin/bash\n";
    temp_file << "{\n";
    temp_file << "  echo \"uci\"\n";
    temp_file << "  sleep 0.1\n";
    temp_file << "  echo \"isready\"\n";
    temp_file << "  sleep 0.1\n";
    temp_file << "  echo \"position fen " << fenCode << "\"\n";
    temp_file << "  sleep 0.1\n";
    temp_file << "  echo \"go depth " << depth << "\"\n";
    temp_file << "  sleep " << estimatedTime << "\n";
    temp_file << "  echo \"quit\"\n";
    temp_file << "} | stockfish\n";
    temp_file.close();


    int result = std::system("bash commands.txt > output.txt");

    if (result != 0) {
        std::cerr << "Command failed with exit code " << result << std::endl;
    } else {
        std::cout << "Command executed successfully." << std::endl;
    }

    std::ifstream file("output.txt");
    std::string line;
    bool isMate = false;

    while (std::getline(file, line)) {
        if (isMate)
            break;
        std::cout << line << '\n';
        auto splitedAnswer = apl::parse_std_vector_view_trim(line, ' ');

        for (int i = 0; i < splitedAnswer.size(); i++) {
            if (splitedAnswer[i] == "seldepth") {
                int i = 0;
            }
            if (splitedAnswer[i] == "cp") {
                if (i + 1 >= splitedAnswer.size())
                    break;
                auto scoreCpStr = splitedAnswer[i + 1];
                auto scoreCpInt = apl::parseInt(scoreCpStr);
            }


            if (splitedAnswer[i] == "bestmove") {

                if (i + 1 >= splitedAnswer.size())
                    break;
                if (splitedAnswer[i + 1] == "(none)" || splitedAnswer[i + 1] == "none") {
                    isMate = true;
                    writeFile();
                }
                afterEngineAnalyzerUpdates(splitedAnswer[i + 1], 0);
                std::cout << "splitedAnswer[i + 1]" << splitedAnswer[i + 1] << std::endl;
            }

            if (splitedAnswer[i] == "mate") {

                if (i + 1 >= splitedAnswer.size())
                    break;

                if (splitedAnswer[i + 1] == "0" || splitedAnswer[i + 1] == "1" ||
                    splitedAnswer[i + 1] == "2") {
                    MDebugFunc("Mate");
                }

                break;
            }
        }
    }
}

static std::vector<Piece> decodeFenCode(const std::string& fen) {
    std::vector<chessdash::Piece> pieces;
    Piece piece{};
    std::istringstream fenStream(fen);
    std::string boardData;
    std::getline(fenStream, boardData, ' '); 

    int row = 8, col = 1;

    for (char c: boardData) {
        if (c == '/') {
            row--;   
            col = 1;
        } else if (isdigit(c)) {
            col += (c - '0'); 
        } else {
            switch (c) {
            case 'R':
            case 'r': piece.type = PieceType::Rook; break;
            case 'N':
            case 'n': piece.type = PieceType::Knight; break;
            case 'B':
            case 'b': piece.type = PieceType::Bishop; break;
            case 'Q':
            case 'q': piece.type = PieceType::Queen; break;
            case 'K':
            case 'k': piece.type = PieceType::King; break;
            case 'P':
            case 'p': piece.type = PieceType::Pawn; break;
            default: break;
            }
            piece.pos = {col, row};
            if (isupper(c)) {
                piece.color = PlayerColor::White;
            } else {
                piece.color = PlayerColor::Black;
            }
            pieces.push_back(piece);
            col++; 
        }
    }


    std::string fenStr = fen;
    size_t pos = fenStr.find(' ');
    if (pos != std::string::npos) {
        fenStr = fenStr.substr(pos + 1);
    }

    for (char ch: fenStr) {
        if (ch == 'w') {
            firstMove = "white";
            break;
        }
        if (ch == 'b') {
            firstMove = "black";
            break;
        }
    }

    return pieces;
}


static int run() {
    auto mode = GameMode::instance();
    mode->reset();

        std::string fen = "r3k3/pbpqb1r1/1p2Q1p1/3pP1B1/3P4/3B4/PPP4P/5RK1 w - - 1 0";

    if (!fen.empty()) {
        genLevelInfo_ = new GeneralFormationInfo;
        std::vector<Piece> decodedPieces = decodeFenCode(fen);
        gameScreen_->game.pieces = decodedPieces;

        for (auto& piece: gameScreen_->game.pieces) {
            if (piece.type == PieceType::King) {
                if (piece.color == PlayerColor::White) {
                    genLevelInfo_->formation.whiteFormationFigures.push_back(
                        {(FormationYamlPiece::PieceType)piece.type, piece.pos}
                    );
                } else {
                    genLevelInfo_->formation.blackFormationFigures.push_back(
                        {(FormationYamlPiece::PieceType)piece.type, piece.pos}
                    );
                }
            }
        }
        for (auto& piece: gameScreen_->game.pieces) {
            if (piece.type == PieceType::King)
                continue;

            if (piece.color == PlayerColor::White) {
                genLevelInfo_->formation.whiteFormationFigures.push_back(
                    {(FormationYamlPiece::PieceType)piece.type, piece.pos}
                );
            } else {
                genLevelInfo_->formation.blackFormationFigures.push_back(
                    {(FormationYamlPiece::PieceType)piece.type, piece.pos}
                );
            }
        }

    } else {
        auto lm = LevelsManager::instance();
        lm->load();

        genLevelInfo_ = &lm->getFormation(2);
    }


    if (genLevelInfo_->formation.blackFormationFigures.empty() &&
        !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        gameScreen_->game.pieces.resize(genLevelInfo_->formation.whiteFormationFigures.size() * 2);
    } else if (!genLevelInfo_->formation.blackFormationFigures.empty() &&
               !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        gameScreen_->game.pieces.resize(
            genLevelInfo_->formation.whiteFormationFigures.size() +
            genLevelInfo_->formation.blackFormationFigures.size()
        );
    } else {
        gameScreen_->game.pieces.resize(2); 
    }

    auto preparingRandomPieces = [](Zchess::PiecesContainer& group, PieceType type,
                                    PointI relativePos, int queueG) {

        auto& piece = group.emplace_back();
        piece.queueG = queueG;
        piece.type = type;
        piece.relativePos = {relativePos.x, relativePos.y};
      
    };


    if (!genLevelInfo_->randGroup.empty()) {
        for (auto& figure: genLevelInfo_->randGroup) {
            for (auto& fig: figure) {
                auto& group = gameScreen_->game.randomPieceQueue.emplace_back();

                for (auto& f: fig) {
                    preparingRandomPieces(group, (PieceType)f.type, f.relativePos, f.queueGroup);
                }
            }
        }
    }

    if (genLevelInfo_->formation.blackFormationFigures.empty() &&
        !genLevelInfo_->formation.whiteFormationFigures.empty()) {
        int idx = 2;
        for (auto& sfWhite: genLevelInfo_->formation.whiteFormationFigures) {
            if (sfWhite.type == FormationYamlPiece::PieceType::King) {
                pieceInfoFilling(
                    0, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos, false, gameScreen_
                );
            } else {
                pieceInfoFilling(
                    idx, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos, false, gameScreen_
                );
                idx++;
            }
        }

        for (auto& sfBlack: genLevelInfo_->formation.whiteFormationFigures) {
            if (sfBlack.type == FormationYamlPiece::PieceType::King) {
                pieceInfoFilling(
                    1, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, 9 - sfBlack.formationPos.y}, false, gameScreen_
                );
            } else {
                pieceInfoFilling(
                    idx, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, 9 - sfBlack.formationPos.y}, false, gameScreen_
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
                pieceInfoFilling(
                    0, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos, false, gameScreen_
                );
            } else {
                pieceInfoFilling(
                    idx, PieceStatus::OnBoard, (PieceType)sfWhite.type, PlayerColor::White,
                    sfWhite.formationPos, false, gameScreen_
                );
                idx++;
            }
        }

        for (auto& sfBlack: genLevelInfo_->formation.blackFormationFigures) {
            if (sfBlack.type == FormationYamlPiece::PieceType::King) {
                pieceInfoFilling(
                    1, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, sfBlack.formationPos.y}, true, gameScreen_
                );
            } else {
                pieceInfoFilling(
                    idx, PieceStatus::OnBoard, (PieceType)sfBlack.type, PlayerColor::Black,
                    {sfBlack.formationPos.x, sfBlack.formationPos.y}, true, gameScreen_
                );
                idx++;
            }
        }
    }
    //    }


    startEngine();


    return 0;
}



static int processCmdline(int argc, char* argv[]) {
    apl::CommandLine cmdline;

    cmdline.addFlag(
        {.name = "help",
         .action = [&] { cmdline.printout(helpHeader).stop(); },
         .desc = "Print this message"}
    );
    cmdline.dup("h", "help");


    cmdline.process(argc, argv);

    if (cmdline.stopped())
        return 2;


    return 0;
}

}

extern "C" int daemon_exit_handler() { return 0; }

int main(int argc, char* argv[]) {
    int retcode = 1;

    apl::Console::println("Chessdash Solver...");

    try {
        if (auto ret = chessdash::processCmdline(argc, argv); ret != 0)
            return ret;

        chessdash::gameScreen_->moveColorStatus_ = chessdash::PlayerColor::White;
        retcode = chessdash::run();

    } catch (std::exception const& e) {
        std::cerr << e.what() << std::endl;
    } catch (...) {
        std::cerr << "exception!" << std::endl;
    }

    return retcode;
}
