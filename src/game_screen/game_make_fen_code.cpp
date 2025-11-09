#include "game_screen.h"

#undef MDebugFunc
#define MDebugFunc MDebugNoop

namespace chessdash {


String GameScreen::makeFenCode(bool isExperimentalGroup, bool isExperimentalOnBoardPiece) {
    std::string fenString{};
    std::string pieceFenSymbol{};
    int emptyCells = 0;
    int PieceQuantityCurrentCell = 0;

    for (int y = 8; y >= 1; y--) {

        for (int x = 1; x <= 8; x++) {
            for (auto& p: game.pieces) {
                auto pos = p.pos;

                if (mode->opponent.status == PlayerStatus::StockFish &&
                    mode->opponent.color == PlayerColor::White &&
                    activePlayerId_ == mode->opponent.playerId) {
                    pos = convertPiecePosition(p.pos);
                    }

                if (pos.x == x && pos.y == y) {
                    if (p.type == PieceType::Pawn) {
                        if (emptyCells > 0) {
                            fenString += std::to_string(emptyCells);
                            emptyCells = 0;
                        }
                        pieceFenSymbol = p.color == PlayerColor::White ? "P" : "p";
                        fenString += pieceFenSymbol;
                        PieceQuantityCurrentCell++;
                        break;
                    }
                    if (p.type == PieceType::Knight) {
                        if (emptyCells > 0) {
                            fenString += std::to_string(emptyCells);
                            emptyCells = 0;
                        }
                        pieceFenSymbol = p.color == PlayerColor::White ? "N" : "n";
                        fenString += pieceFenSymbol;
                        PieceQuantityCurrentCell++;
                        break;
                    }
                    if (p.type == PieceType::Bishop) {
                        if (emptyCells > 0) {
                            fenString += std::to_string(emptyCells);
                            emptyCells = 0;
                        }
                        pieceFenSymbol = p.color == PlayerColor::White ? "B" : "b";
                        fenString += pieceFenSymbol;
                        PieceQuantityCurrentCell++;
                        break;
                    }
                    if (p.type == PieceType::Rook) {
                        if (emptyCells > 0) {
                            fenString += std::to_string(emptyCells);
                            emptyCells = 0;
                        }
                        pieceFenSymbol = p.color == PlayerColor::White ? "R" : "r";
                        fenString += pieceFenSymbol;
                        PieceQuantityCurrentCell++;
                        break;
                    }
                    if (p.type == PieceType::Queen) {
                        if (emptyCells > 0) {
                            fenString += std::to_string(emptyCells);
                            emptyCells = 0;
                        }
                        pieceFenSymbol = p.color == PlayerColor::White ? "Q" : "q";
                        fenString += pieceFenSymbol;
                        PieceQuantityCurrentCell++;
                        break;
                    }
                    if (p.type == PieceType::King) {
                        if (emptyCells > 0) {
                            fenString += std::to_string(emptyCells);
                            emptyCells = 0;
                        }
                        pieceFenSymbol = p.color == PlayerColor::White ? "K" : "k";
                        fenString += pieceFenSymbol;
                        PieceQuantityCurrentCell++;
                        break;
                    }
                }
            }

            if (PieceQuantityCurrentCell == 0) {
                emptyCells++;
            }

            PieceQuantityCurrentCell = 0;
        }

        if (emptyCells > 0) {
            auto s = std::to_string(emptyCells);
            fenString += s;
            emptyCells = 0;
        }

        if (y < 9 && y > 1) {
            fenString += "/";
        }
    }


    if (!twoMovePawn_.empty()) {

        String moveColorString;
        if (isExperimentalGroup && !isExperimentalOnBoardPiece) {
            if (mode->own.color == PlayerColor::White) {
                moveColorString = "w";
            } else {
                moveColorString = "b";
            }
        } else {
            if (moveColorStatus_ == PlayerColor::White) {
                moveColorString = "w";
            } else {
                moveColorString = "b";
            }
        }
        fenString +=
            " " + moveColorString + " " + "--" + " " + twoMovePawn_ + " " + "0" + " " + "1";
        twoMovePawn_ = {};

    } else {
        String moveColorString;
        if (isExperimentalGroup && !isExperimentalOnBoardPiece) {
            if (mode->own.color == PlayerColor::White) {
                moveColorString = "w";
            } else {
                moveColorString = "b";
            }
        } else {
            if (moveColorStatus_ == PlayerColor::White) {
                moveColorString = "w";
            } else {
                moveColorString = "b";
            }
        }

        fenString += " " + moveColorString + " " + "--" + " " + "-" + " " + "0" + " " + "1";
    }

    return fenString;
}


void GameScreen::processFenCode(StringA fenString, bool isExperimentalGroup, bool isExperimentalOnBoardPiece)
{
    if (M::getCurrentThreadId() == App::mainThreadId) {
        MDebugTrap();
    }

    if (!isExperimentalGroup && isExperimentalOnBoardPiece) {

        experimentalFenCurrent_ = fenString;

    } else if (isExperimentalGroup && !isExperimentalOnBoardPiece) {
        experimentalFenCurrent_ = fenString;

        thinkStockFish(true, false);

    } else {
        fenCurrent_ = fenString;
    }
}



} // namespace zchess