#pragma once

#include "../chessdash_types.h"
#include "../zchess/game_piece.h"

namespace chessdash {

struct GameLayout {

    Cord cellSize;
    Rect game;
    Rect field;
    SizeI fieldDims;

    Rect board;
    Rect secondBoard;
    Rect whiteRandomPiecesBox;
    Rect blackRandomPiecesBox;
    SizeI boardDims;

    bool doubleBoardMaxForPhone = false;
    bool doubleBoardMaxForPhoneWithoutRandPieces = false;

    Cord boardNumSize{};
    Cord boardTextSize{};

    Point cellsNumbering = {40, 0.75};
    Point cellsLetterNumbering = {0.83, 20};

    Point ownClockPos{};
    Point opoClockPos{};
    Size timerImgSize{};

    Point eatenFiguresDots{};
    Rect doubleBoardOwnClockImgRect{};
    Rect doubleBoardOpponentClockImgRect{};

    Rect ownClockImgRect{};
    Rect opponentClockImgRect{};

    Point doubleBoardOwnTimerPos{};
    Point doubleBoardOpponentTimerPos{};
    Rect ownTimerRect{};
    Rect opponentTimerRect{};


    Point ownTimerPos{};
    Point opponentTimerPos{};

    Point levelNamePos{};


    Point ownSideMessageOnBoardPos_{};
    Flags ownSideMessageOnBoardFlag_{};

    Point ownSideCheckMessageOnBoardPos_{};
    Flags ownSideCheckMessageOnBoardFlag_{};


    Point opponentSideMessageOnBoardPos_{};
    Flags opponentSideMessageOnBoardFlag_{};

    Point opponentSideCheckMessageOnBoardPos_{};
    Flags opponentSideCheckMessageOnBoardFlag_{};


    Rect doubleBoardOwnTimerBlinkEffectPos{};
    Rect doubleBoardOpponentTimerBlinkEffectPos{};

    Rect ownTimerBlinkEffectPos{};
    Rect opponentTimerBlinkEffectPos{};

    Size buttonSize = {};

    double fullWidth = Env::layoutSize.w;
    double fullHeight = Env::layoutSize.h;
    Size progressSize{};

    Rect stockFishThinkingOnProcessIconPos{};
    Rect ownTimerOnProcessIconPos{};
    Rect opponentTimerOnProcessIconPos{};
    Rect doubleBoardOpponentResignButtonRect{};
    Rect doubleBoardOwnResignButtonRect{};

    Point timerIconMovementDelta = {0, 10};

    Rect opponentResignButtonPos{};
    Rect ownResignButtonPos{};


    Rect doubleBoardOpponentDrawButtonRect{};
    Rect doubleBoardOwnDrawButtonRect{};

    Rect opponentDrawButtonRect{};
    Rect ownDrawButtonRect{};

    Point selectPieceDialogPos = {1.3, 2.5};

    Size eatenPiecePrimResize = {1.7, 1.7};
    Point eatenPieceDistanceFromBoard{};

    double distanceBetweenEatenPiecesPrim = 0.4;
    double ownSideEatenPiecePosX = 1;
    double opponentSideEatenPiecePosX = 1;

    double eatenPiecesShownCount_ = 5.0;

    Point eatenFiguresDotsPos{};
    Point doubleBoardOpponentRandPiecesPos{};
    Point doubleBoardOpponentPiecesPos{};
    Point doubleBoardOwnPiecesPos{};

    Cord doubleBoardLeftMargin{};
    Cord doubleBoardVertMargin{};
    Cord doubleBoardMarginFromRandBoard = 6;


    void init();
    Cord computeBoardCellSize();

    Point gameOverTextOwnPos{};
    Point gameOverTextOpponentPos{};

    Rect ownSideDialogRect{};
    Rect opponentSideDialogRect{};

    bool isTwoBoardsMiddleDistanceSmall_ = false;


};


}  // namespace chessdash
