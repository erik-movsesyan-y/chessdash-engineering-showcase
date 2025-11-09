#include "game_layout.h"
#include "../game_screen.h"

#include <mangl/environment.h>

#include <cmath>

namespace chessdash {

Cord GameLayout::computeBoardCellSize() {
    auto mode = GameMode::instance();

    auto full = Env::getFullArea();
    auto safe = Gui::getGameArea();
    auto field = full;
    auto left = safe.x - full.x;
    auto right = full.right() - safe.right();
    auto xmargin = std::max(left, right);

    Cord userMargin = doubleBoardMarginFromRandBoard;
    auto top = full.top() - safe.top();
    if (top == 0)
        top = userMargin;
    auto bottom = safe.y - full.y;
    if (bottom == 0)
        bottom = userMargin;

    auto ymargin = std::max(top, bottom);

    Cord cs{};
    if (mode->isDoubleBoard) {
        doubleBoardLeftMargin = xmargin;
        doubleBoardVertMargin = ymargin;
        if (doubleBoardLeftMargin == 0)
            doubleBoardLeftMargin = doubleBoardMarginFromRandBoard;

        auto width = full.w - doubleBoardLeftMargin * 2 - doubleBoardMarginFromRandBoard;

        if (doubleBoardMaxForPhone) {
            cs = width / (8 + 3);
        } else {
            cs = width / (8 + 4);
        }

        auto boardsTotalHeight = cs * 16;
        auto doubleBoardGap = 6;
        if (boardsTotalHeight + doubleBoardGap > full.h - doubleBoardVertMargin * 2) {
            boardsTotalHeight = full.h - doubleBoardVertMargin * 2 - doubleBoardGap;
            cs = boardsTotalHeight / (8 + 8);
        }

    } else {
        cs = (full.w - xmargin * 2) / fieldDims.w;
        Cord height = cs * fieldDims.h;

        auto availHeight = full.h - top - bottom;
        if (availHeight < height) {
            cs = availHeight / fieldDims.h;
        }
    }

    return cs;
}

void GameLayout::init() {
    auto mode = GameMode::instance();

    auto full = Env::getFullArea();
    game = Gui::getGameArea();

    boardDims = {8, 8};

    fieldDims.w = boardDims.w;
    fieldDims.h = boardDims.w + 2 * 3;

    Cord leftMargin = 0;
    Cord xMargin = 3;

    if (Env::isPhone()) {
        if (full.h / full.w > 2 && mode->isDoubleBoard) {
            doubleBoardMaxForPhone = true;
        }
    }

    cellSize = computeBoardCellSize();

    field.w = cellSize * fieldDims.w;
    field.h = cellSize * fieldDims.h;

    if (mode->isDoubleBoard) {
        field.x = doubleBoardLeftMargin;
        field.y = doubleBoardVertMargin;
    } else {
        field.x = full.x + (full.w - field.w) / 2;
        field.y = game.y + (game.h - field.h) / 2;
    }

    if (doubleBoardMaxForPhone) {
        board.x = field.x;
        board.w = field.w;
        board.h = board.w;

        if (mode->randPiecesContainer.empty()) {
            board.y = field.y;
            doubleBoardMaxForPhoneWithoutRandPieces = true;
        } else {
            board.y = field.y + cellSize * 3;
        }
    } else if (mode->isDoubleBoard) {
        board.x = field.x;
        board.w = field.w;
        board.h = board.w;
        board.y = field.y;
    } else {
        board.x = field.x;
        board.w = field.w;
        board.h = board.w;
        board.y = field.y + cellSize * 3;
    }

    if (mode->isDoubleBoard) {
        secondBoard.x = full.right() - cellSize * 8 - board.x;
        secondBoard.w = field.w;
        secondBoard.h = board.w;
        secondBoard.y = full.top() - cellSize * 8 - board.y;
    }

    if (mode->isDoubleBoard && doubleBoardMaxForPhone) {
        whiteRandomPiecesBox.x = board.x + board.w + 3.5 * cellSize;
        whiteRandomPiecesBox.w = board.w - 4 * cellSize;
        whiteRandomPiecesBox.h = 2 * cellSize;
        whiteRandomPiecesBox.y = board.y + cellSize * 5 - timerImgSize.h;
    } else if (mode->isDoubleBoard) {
        whiteRandomPiecesBox.x = board.x + board.w + 3.5 * cellSize;
        whiteRandomPiecesBox.w = board.w - 4 * cellSize;
        whiteRandomPiecesBox.h = 2 * cellSize;
        whiteRandomPiecesBox.y = board.y + cellSize * 6;
    } else {
        whiteRandomPiecesBox.x = board.x + 2 * cellSize;
        whiteRandomPiecesBox.w = board.w - 4 * cellSize;
        whiteRandomPiecesBox.h = 2 * cellSize;
        whiteRandomPiecesBox.y = board.y - whiteRandomPiecesBox.h - cellSize;
    }

    if (doubleBoardMaxForPhone) {
        blackRandomPiecesBox.x = board.x - cellSize;
        blackRandomPiecesBox.w = secondBoard.w - 4 * cellSize;
        blackRandomPiecesBox.h = 2 * cellSize;
        blackRandomPiecesBox.y = secondBoard.y + 3 * cellSize;
    } else if (mode->isDoubleBoard) {
        blackRandomPiecesBox.x = board.x - cellSize;
        blackRandomPiecesBox.w = secondBoard.w - 4 * cellSize;
        blackRandomPiecesBox.h = 2 * cellSize;
        blackRandomPiecesBox.y = secondBoard.y + cellSize;
    } else {
        blackRandomPiecesBox.x = board.x + 2 * cellSize;
        blackRandomPiecesBox.w = board.w - 4 * cellSize;
        blackRandomPiecesBox.h = 2 * cellSize;
        blackRandomPiecesBox.y = board.y + board.h + cellSize;
    }

    if (!doubleBoardMaxForPhone && mode->isDoubleBoard) {
        timerImgSize = {2.5 * cellSize, cellSize};
        buttonSize = {4 * cellSize, cellSize};
    } else if (mode->isDoubleBoard) {
        timerImgSize = {3 * cellSize, cellSize};
        buttonSize = {3 * cellSize, cellSize};
    } else {
        timerImgSize = {1.8 * cellSize, 0.8 * cellSize};
        buttonSize = {1.8 * cellSize, 0.8 * cellSize};
    }

    boardNumSize = cellSize / 6;
    boardTextSize = cellSize / 5;

    ownClockPos = {whiteRandomPiecesBox.x, whiteRandomPiecesBox.y};
    opoClockPos = {blackRandomPiecesBox.x, blackRandomPiecesBox.y};

    eatenFiguresDots = {ownClockPos.x, ownClockPos.y + 15};

    if (doubleBoardMaxForPhone) {
        doubleBoardOwnClockImgRect = {
            secondBoard.right() - timerImgSize.w,
            ownClockPos.y, timerImgSize.w, timerImgSize.h
        };
    } else {
        doubleBoardOwnClockImgRect = {
            board.x + board.w + whiteRandomPiecesBox.w + doubleBoardMarginFromRandBoard -
                timerImgSize.w,
            ownClockPos.y, timerImgSize.w, timerImgSize.h
        };
    }

    if (doubleBoardMaxForPhone) {
        doubleBoardOpponentClockImgRect = {
            board.left(), opoClockPos.y, timerImgSize.w, timerImgSize.h
        };
    } else {
        doubleBoardOpponentClockImgRect = {
            secondBoard.x - blackRandomPiecesBox.w - doubleBoardMarginFromRandBoard, opoClockPos.y,
            timerImgSize.w, timerImgSize.h
        };
    }

    doubleBoardOwnTimerPos = {ownClockPos.x - timerImgSize.w + cellSize / 2, ownClockPos.y + 16};
    doubleBoardOpponentTimerPos = {
        opoClockPos.x + timerImgSize.w + cellSize + 3, opoClockPos.y + 16
    };

    ownTimerPos = {board.x + xMargin, ownClockPos.y};
    opponentTimerPos = {board.x + xMargin, opoClockPos.y + 2 * cellSize - timerImgSize.h};

    levelNamePos = {board.right() - xMargin, opponentTimerPos.y + timerImgSize.h / 2};

    if (mode->isDoubleBoard) {
        ownTimerRect = doubleBoardOwnClockImgRect;
        opponentTimerRect = doubleBoardOpponentClockImgRect;
    } else {
        ownTimerRect = {ownTimerPos.x, ownTimerPos.y, timerImgSize.w, timerImgSize.h};
        opponentTimerRect = {
            opponentTimerPos.x, opponentTimerPos.y, timerImgSize.w, timerImgSize.h
        };
    }

    doubleBoardOwnTimerBlinkEffectPos = {
        ownClockPos.x - timerImgSize.w + cellSize / 2, ownClockPos.y + 7.5, 4, 14
    };
    doubleBoardOpponentTimerBlinkEffectPos = {
        opoClockPos.x + timerImgSize.w + cellSize, opoClockPos.y + 7.5, 4, 14
    };

    ownTimerBlinkEffectPos = {
        board.x + timerImgSize.w / 2.5, ownClockPos.y + timerImgSize.h / 4, 4, 14
    };
    opponentTimerBlinkEffectPos = {
        board.x + timerImgSize.w / 1.8, opoClockPos.y + 2 * cellSize - 14 - timerImgSize.h / 4, 4,
        14
    };

    ownClockImgRect = {
        board.x + xMargin, ownClockPos.y,
        timerImgSize.w, timerImgSize.h
    };

    opponentClockImgRect = {
        board.x + xMargin, opoClockPos.y + 2 * cellSize - timerImgSize.h,
        timerImgSize.w, timerImgSize.h
    };

    auto layoutSize = Env::getFullArea();

    progressSize = {layoutSize.w * 0.735, layoutSize.h * 0.339};
    Coord marginFromSide = 3;
    Coord marginFromBottomSide = 2;

    stockFishThinkingOnProcessIconPos = {
        board.x + board.w - cellSize / 2 - marginFromSide, game.top() - 40, cellSize / 4,
        cellSize / 4
    };

    ownTimerOnProcessIconPos = {
        ownTimerRect.x + marginFromSide,
        ownTimerRect.y + ownTimerRect.h / 2 - timerIconMovementDelta.y + marginFromBottomSide,
        ownTimerRect.h / 4, ownTimerRect.h / 4
    };

    opponentTimerOnProcessIconPos = {
        opponentTimerRect.right() - opponentTimerRect.h / 4 - marginFromSide -
            timerIconMovementDelta.y,
        opponentTimerRect.y + opponentTimerRect.h / 2 - timerIconMovementDelta.y +
            marginFromBottomSide,
        opponentTimerRect.h / 4, opponentTimerRect.h / 4
    };

    if (doubleBoardMaxForPhone) {
        doubleBoardOpponentResignButtonRect = {
            board.left(), secondBoard.y + 5 * cellSize - doubleBoardMarginFromRandBoard,
            buttonSize.w, buttonSize.h
        };
    } else {
        doubleBoardOpponentResignButtonRect = {
            secondBoard.x - blackRandomPiecesBox.w - doubleBoardMarginFromRandBoard,
            secondBoard.y + 3 * cellSize - doubleBoardMarginFromRandBoard, buttonSize.w,
            buttonSize.h
        };
    }

    if (doubleBoardMaxForPhone) {
        doubleBoardOwnResignButtonRect = {
            secondBoard.right() - buttonSize.w,
            board.y + 2 * cellSize + doubleBoardMarginFromRandBoard, buttonSize.w, buttonSize.h
        };
    } else {
        doubleBoardOwnResignButtonRect = {
            board.x + board.w + whiteRandomPiecesBox.w + doubleBoardMarginFromRandBoard -
                buttonSize.w,
            board.y + 4 * cellSize + doubleBoardMarginFromRandBoard, buttonSize.w, buttonSize.h
        };
    }

    ownResignButtonPos = {
        board.x + board.w - buttonSize.w - xMargin, whiteRandomPiecesBox.y + cellSize,
        buttonSize.w, buttonSize.h
    };

    opponentResignButtonPos = {
        board.x + board.w - buttonSize.w - xMargin,
        blackRandomPiecesBox.y + cellSize - buttonSize.h,
        buttonSize.w, buttonSize.h
    };

    if (doubleBoardMaxForPhone) {
        doubleBoardOpponentDrawButtonRect = {
            board.left(), secondBoard.y + 6 * cellSize, buttonSize.w, buttonSize.h
        };
    } else {
        doubleBoardOpponentDrawButtonRect = {
            secondBoard.x - blackRandomPiecesBox.w - doubleBoardMarginFromRandBoard,
            secondBoard.y + 4 * cellSize, buttonSize.w, buttonSize.h
        };
    }

    if (doubleBoardMaxForPhone) {
        doubleBoardOwnDrawButtonRect = {
            secondBoard.right() - timerImgSize.w,
            board.y + 1 * cellSize, buttonSize.w, buttonSize.h
        };
    } else {
        doubleBoardOwnDrawButtonRect = {
            board.x + board.w + whiteRandomPiecesBox.w + doubleBoardMarginFromRandBoard -
                buttonSize.w,
            board.y + 3 * cellSize, buttonSize.w, buttonSize.h
        };
    }

    ownDrawButtonRect = {
        board.x + board.w - buttonSize.w - xMargin, whiteRandomPiecesBox.y,
        buttonSize.w, buttonSize.h
    };

    if(mode->opponent.status == PlayerStatus::StockFish){
        ownResignButtonPos = ownDrawButtonRect;
    }

    opponentDrawButtonRect = {
        board.x + board.w - buttonSize.w - xMargin,
        blackRandomPiecesBox.y + 2 * cellSize - buttonSize.h,
        buttonSize.w, buttonSize.h
    };

    eatenPieceDistanceFromBoard = {cellSize, cellSize / 1.2};
    eatenFiguresDotsPos = {cellSize / 2, cellSize / 2};
    doubleBoardOpponentRandPiecesPos = {doubleBoardMarginFromRandBoard + 2 * cellSize, cellSize};
    doubleBoardOpponentPiecesPos = {-1 * cellSize + doubleBoardMarginFromRandBoard, cellSize};

    if (mode->isDoubleBoard) {
        auto twoBoardsDistance = secondBoard.y - (board.y + board.h);
        if (twoBoardsDistance <= cellSize * 1.5) {
            eatenPieceDistanceFromBoard = {cellSize, cellSize / 6};
            eatenFiguresDotsPos = {cellSize / 2, (cellSize / 6.8) * -1};

            eatenPiecesShownCount_ = 3.0;
            isTwoBoardsMiddleDistanceSmall_ = true;
        }
    }

    gameOverTextOwnPos = {
        whiteRandomPiecesBox.x + whiteRandomPiecesBox.w / 2,
        whiteRandomPiecesBox.y + whiteRandomPiecesBox.h + cellSize / 2
    };

    gameOverTextOpponentPos = {
        blackRandomPiecesBox.x + blackRandomPiecesBox.w / 2, blackRandomPiecesBox.y - cellSize / 2
    };

    Cord dialogHeight = 110;

    if(mode->isDoubleBoard){
        ownSideDialogRect = {board.x, doubleBoardOwnDrawButtonRect.y, game.w - 2 * board.x, dialogHeight};
        opponentSideDialogRect = {board.x, doubleBoardOpponentDrawButtonRect.y - dialogHeight + timerImgSize.h, game.w - 2 * board.x, dialogHeight};
    }else{
        ownSideDialogRect = {ownTimerPos.x, ownTimerPos.y, game.w - 2 * ownTimerPos.x, dialogHeight};
        opponentSideDialogRect = {opponentTimerPos.x, opponentTimerPos.y - dialogHeight + timerImgSize.h, board.w - 2 * opponentTimerPos.x, dialogHeight};
    }
}

} // namespace chessdash
