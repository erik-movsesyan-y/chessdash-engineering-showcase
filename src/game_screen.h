#pragma once

#include "screen.h"
#include "character.h"

#include "zchess/player.h"
#include "zchess/schedule_task_context.h"

#include "./zchess/levels_manager.h"
#include "zchess/zchess.h"
#include "game_screen/game_layout.h"

#include <mangl/effects.h>

#include <components/clock_display_component.h>

#include "game_mode.h"

#include <sstream>
#include <thread>

namespace chessdash {

class GameScreen: public Screen {
    using Self = GameScreen;
    friend class Client;

public:
    GameMode* mode_ = GameMode::instance();
    GameMode* mode = GameMode::instance();
    GameLayout layout;
    Zchess game;
    Player player;
    ScheduleTaskContext currentWorkerThreadTask_;

public:
    std::atomic_bool receivedEngineAnswer_{};
    void setReceivedEngineAnswer();
    std::atomic_bool receivedEngineAnswerMainFigure_{};
    std::atomic_bool receivedEngineAnswerArtificiallyReducedEngineDepth_{};
    bool vsCompDashModeKingEatenStatus_ = false;

    PointI receivedEngineAnswerPosStart_{};
    PointI receivedEngineAnswerPosEnd_{};
    char receivedEngineAnswerTransformedFigure_{};

    std::string receivedEngineAnswerText_{};

    void receivedEngineAnswerFunc(std::stringstream& result) {
        receivedEngineAnswerText_ = result.str();
        result.clear();
    }

private:
    ScheduleTriggerTimed scheduleGameOverDialogSwitch_, scheduleDrawDialogSwitch_;

public:

    std::atomic_bool finishFlag_;
    bool clientConnected_{};

    std::vector<Piece>* piecesVec_{};

    void stockFishInit();
    void thinkStockFish(bool isExperimentalGroup = false, bool isExperimentalOnBoardPiece = false);
    void onOpponentAction(std::string_view analyseString, int stringStatus);
    void processEngineResult(const std::string& result);

    void processEngineResult(std::stringstream& result) {
        processEngineResult(result.str());
        result.clear();
    }

private:
    uint64_t workerThreadBeginTime_{};
    uint64_t getCurrentTimer();

    std::jthread workerThread_;
    std::atomic_bool workerThreadFinish_{};
    std::mutex workerThreadMutex_;
    std::condition_variable workerThreadCv_;
    bool engineRandGroupsTestingPending_ = false;
    void workerThreadBody();
    void startScheduleTask(ScheduleTaskContext::WorkerThreadTaskType task);

    void processScheduledTasksResult();

    GameCharacter obj;

protected:
    void onStart() override;
    void onPause() override;
    void onResume() override;
    void onBack() override;

    void onTimer(Timestamp timestamp) override;

    void onRelease() override;

private:
    bool justResumed_{};

public:
    bool oneDeviceWithDashMode = false;
    bool vsCompWithDashMode = false;

public:
    int chosenTimeSecond_{};
    Timestamp countdownOwnTime_{};
    Timestamp countdownOpponentTime_{};
    Timestamp countdownOwnSeconds_{}, lastCountdownOwnSeconds_{};
    Timestamp countdownOpponentSeconds_{}, lastCountdownOpponentSeconds_{};

    int ownSeconds_{};
    Timestamp ownRemainingTime{};
    int opponentSeconds_{};
    Timestamp opponentRemainingTime_{};

    bool plusTime_ = false;
    int plusSecond_ = 0;
    bool isPlusTimeGame_ = false;

    ClockDisplayComponent ownClock_, oppClock_;

    LabelP opponentSideEatenFiguresDifference_{};
    LabelP ownSideEatenFiguresDifference_{};

    LabelP ownEatenFiguresDots_{};
    LabelP opponentEatenFiguresDots_{};

    LabelP ownSideMessageOnBoard_{};
    LabelP opponentSideMessageOnBoard_{};

    LabelP levelNameOwnSide_{};

    PrimP ownClockImg_{};
    PrimP opponentClockImg_{};

    ButtonP ownRePlayButton_{};
    ButtonP ownResignButton_{};
    ButtonP ownDrawButton_{};
    ButtonP opponentRePlayButton_{};
    ButtonP opponentResignButton_{};
    ButtonP opponentDrawButton_{};

    PrimP engineThinkingProcess_{};
    PrimP ownTimerIconProcess_{};
    PrimP opponentTimerIconProcess_{};

    bool engineThinkingActive_ = false;
    Timestamp engineThinkingNextTimestamp_{};
    Timestamp thinkingIconDeltaTimeStamp_ = 0.1;

    int engineThinkingBoxIdx_ = 1;

    void updateTimer(bool isOwnTurn);

public:
    String pieceMove_;
    String fenCurrent_{};
    String experimentalFenCurrent_{};
    String twoMovePawn_{};

    std::vector<int> groupScoreCpVector_{};
    std::vector<Piece> movingPiecesGroup_{};
    std::vector<Piece> testingAllPieces_{};
    std::vector<Piece>* allPieces_{};
    std::vector<Piece> premoveMovingPiecesGroup_{};
    std::vector<Piece> justPutRandomGroupPiecesInfo_{};
    std::vector<String> positionsFensCollecting_{};

    PointI randomPiecesStartPos_{};
    PointI randomPiecesEndPos_{};
    PointI onBoardAiBestMoveEndPos_{};
    PointI onBoardAiBestMoveStartPos_{};
    PointI activePiecePos_{};
    PointI premovePiecePosStart_{};
    PointI premovePiecePosEnd_ = {0, 0};

    int movesCount_{};
    int movesCountStatus_{};

    int engineMovesCount_{};
    int movesRightCount_{};

    int movesWithoutEating_{};
    int onBoardAiBestMoveScoreCp_{};
    int stockFishDepth_ = 7;
    int changedStockFishDepth_ = 1;
    int64_t activePlayerId_{};
    int clickedPieceRelativePosY_ = 0;
    int eatenPiecesValuesDifference_ = 0;

    int dashModeOwnMissedMoves_ = 0;
    int dashModeOpponentMissedMoves_ = 0;

    int vsCompSkipRandNum_ = {};
    bool vsCompSkipMoveStatus_ = false;
    void vsCompSkipMoveProcess();
    void vsCompSkipMoveRandNumGenerator();
    void packetStatePreparingToSend(char state);
    void packetDashSkeepMovePreparingToSend(bool isGameOver = false);

    char laserEngineTransformedPawn_{};

    bool packetReceivedOnProcessStatus_ = false;
    bool packetReceivedOneMainPieceMoveOnBoard_ = false;
    bool packetReceivedEatenKingDashMode_ = false;
    bool packetReceivedEatenPiece_ = false;

    bool puttingRandGroupAllowedStatus_ = false;

    bool isActiveField_ = false;
    bool isCycleAndUpdatePossSteps_ = false;
    bool hasActivePiecePossStep_ = true;
    bool killedStatus_ = false;
    bool isRandomPiece_ = false;
    bool isGroup_ = false;
    bool allowedRandomPiecesStatus_ = true;
    bool isAiRandomPiecesOnBoard = true;

    bool isRandomPiecesOnField = true;

    bool isAllowedToEat = false;

    bool onBoardPieceMoveProcess = false;
    bool engineThinkingProcessActive = false;

    bool isOnProcess_ = false;
    bool isRandPiecesGroupCalculate_ = false;
    bool movingProcess_ = false;
    bool premoveGroupProcess_ = false;
    bool premoveGroupStatus_ = false;
    bool premoveGroupPutStatus_ = false;
    bool premoveCheckMyKing_ = false;
    bool premoveFenPushedInVector_ = false;
    bool premoveAfterGroupPutFendCode_ = false;
    bool isNotAllowedToDoPremove_ = false;
    bool showCheckStatusAfterPremove_ = false;

    bool firstPlayerNewGroupPermission = true;
    bool firstPlayerNewGroupPermissionMorePawns_ = true;
    bool secondPlayerNewGroupPermission = true;
    bool secondPlayerNewGroupPermissionMorePawns_ = true;

    bool mateCheckingProcess = false;

    bool isRandGroupBoardOnClick_ = false;

    bool isCheck_ = false;
    GameCharacter checkPieceObj;
    PointI checkedKingPos_ = {};
    bool isDoubleCheck_ = false;
    bool isMateByEngine_ = false;

    int gamePieceIdx_ = 4;

    int randPiecesStartPiecesCount_ = {};

    int firstPlayerRandomPiecesGroupVectorIndex_ = 0;
    int secondPlayerRandomPiecesGroupVectorIndex_ = 0;
    int firstPlayerAllowedRandomPiecesCount_ = 0;
    int secondPlayerAllowedRandomPiecesCount_ = 0;

    enum class ActivePieceColor { Black, White, Unknown };
    PlayerColor activePieceColor_{PlayerColor::Unknown};

    PlayerColor moveColorStatus_{PlayerColor::Unknown};

    PlayerColor resignedUserColor_{PlayerColor::Unknown};

    enum class StockFishAnalyseStatus { onBoardFigure, randomGroup, mainFigure, Unknown };
    StockFishAnalyseStatus stockFishAnalyseStatus_{StockFishAnalyseStatus::Unknown};

    CharacterStatus status_{CharacterStatus::Idle};

    String lastBestMove_{};

private:
    PrimP ownTimerBlinkEffect_;
    PrimP opponentTimerBlinkEffect_;

    GeneralFormationInfo* genLevelInfo_{};
    CampaignPackage* formationInfo_{};

    Timestamp animationMoveDuration_{1};
    Timestamp animationMoveTimestamp_{};
    std::size_t animationMoveIndex_{};

    Timestamp startTimestamp_{}, currentTimestamp_{}, lastTimestamp_{}, pauseTimestamp_{};
    Timestamp gameTime_{}, idleTime_{};

public:
    void createScene();
    bool gameOver_{false}, gamePaused_{false}, gameStarted_{false};

    static PrimP tutorialFingerPrim;

public:
    bool selectScreenStatus_ = false;
    Piece* transformedPawn_{};
    Piece* eatenFigureByTransformedPawn_{};
    Piece* secondBoardTransformedPawn_{};
    Piece* eatenFigureFromPremovedTrasnformedPawn_{};
    PointI transformedPawnStartPos_{};
    PointI eatenFigureFromPremovedTrasnformedPawnPos_{};
    bool isPremoveTransformedPawn_ = false;
    bool isPremoveTransformedPawnEatenOppFigure_ = false;
    PieceType premoveTransformedPawnType_ = PieceType::Unknown;
    TwoMovedPawn twoMoveOpponentPawn_{};

public:
    void eatenKingDashModeStatusChanges(Piece& piece);

    void preparingGroupPremove(Piece& piece, PointI clickedPosition);
    bool movingPiecesGroupOneDeviceMode(Piece& piece, PointI clickedPosition, PointI startClickedPos);
    bool movingPiecesGroupMultiplayerMode(
        Piece& piece, PointI clickedPosition, PointI startClickedPos,
        bool isFromPacketReceived = false
    );
    bool movingPiecesGroupOtherModes(Piece& piece, PointI clickedPosition, PointI startClickedPos);

    void preparingOnePiecePremove(Piece& piece, PointI clickedPos);
    bool afterOnePieceMoveStartingPremoveProcess(
        PlayerColor moveColorStatus, bool isFromPacketSkippedStatus = false
    );

    void afterPremoveGroupPut(bool changeMoveColorStatus = false);

public:
    void mainFigureMovingProcessed();
    void vsCompDashModeKingEatenProcess_();
    void artificiallyReducedEngineDepthFigureMovingProcessed();
    void engineFigureMovingProcessed();
    void allowedPiecesCountFunc();
    void showingTutorialScreenLogicFunc();
    void allowedRandomPiecesDetermination();
    void timerWorkingLogicFunc();
    void engineThinkingProcessedBegin();

    void showPiece(
        int vectorPos, PieceStatus status, PieceType type, PlayerColor color, PointI position,
        bool isMakePosConversation = true
    );

    void randomPieceGroupPermission();

    void movePieceGroup(
        Piece& piece, PointI clickedPosition, PlayerColor groupPieceColor,
        PointI touchesBeginPos = {-101, -101}, bool isFromPacketReceived = false
    );

    void movePiece(
        Piece& piece, PointI pos, char transformedFigureType = {},
        bool openTransformedPawnDialog = true
    );
    void allowedCell(
        Piece& piece, bool checkStatus = false, bool isReduceEngineDepth = false
    );
    void allowedCellsForBishopAndQueen(Piece& piece);
    void possCellsForBishopAndQueen(Piece& piece);
    void allowedCellsForRookAndQueen(Piece& piece);
    void possCellsForRookAndQueen(Piece& piece);
    bool isSameColorPiece_ = false;
    bool isDiagonalCheck_ = false;
    int piecePossibleCellIdx_ = 0;

    void flipVertPieces();

    enum class FlipDirection { Horz, Vert };
    void flipPiecesSpecificWay(Piece& piece, FlipDirection flipVariant, bool isFlipped = false);

    void fillActiveRedCells(PlayerColor pieceColor, PointI activeCellPos);
    void findAndClearActiveCellColor(PointI activeCellPos);
    void clearCurrentCellColor(BoardCell& cell);
    void clearAllActiveCellColor();
    void clearAllPremoveActiveCellColor();
    void fillOneCellColor(PlayerColor pieceColor, PointI piecePos);
    void fillOneCellColorAfterOnePieceMove(GameBoard& board, Piece& piece);
    void calculateBestPosition();
    String makeFenCode(bool isExperimentalGroup = false, bool isExperimentalOnBoardPiece = false);
    void processFenCode(
        StringA fenString, bool isExperimentalGroup = false, bool isExperimentalOnBoardPiece = false
    );

    void checkPathFinder(Piece& piece, PointI checkPos, bool clearVectorStatus = true);
    void checkingMateStatus(
        bool ownKingCheckStatus = false, bool ignoreDrawStatus = false, bool ignoreMate = false
    );
    void checkingDrawStatus(bool isForTest = false);
    void changedMoveColorDrawStatus();
    void changePlayersIdForTest();
    void changeMoveColorStatus();
    void twoMovedPawnInfoCleaning();
    void gameOverFunc(
        bool isTimeOut = false, bool isThreeMovePassed = false, bool isResigned = false,
        bool isDrawGameOver = false
    );

    void showMessageOnBoard(
        StringA message = {}, bool isCheck = false, bool isOpponentKingUnderCheck = false
    );

    void showGameOverToast(const String& toastText);
    void gameOverDrawFunc(StringA drawText = {});
    void changeTimerOnOff(bool isMovePassed = false);
    void timerIconOnProcessSwitch(bool ownOnTimerIconStatus, bool opponentOnTimerIconStatus);
    void duplicationTwoBoards(bool isMoveDone = false);
    void equalizationDoubleBoardTwoVectors();
    void afterMoveCheckings(PointI startPosition, PointI clickedPosition, Piece& piece);
    void dashModeEatenKingGameOver(Piece& piece, PointI pos);
    void transformedPawnCancel();

    void cellColorChange(Piece& piece);

    void afterSkeepingMove(bool isOwnMissedMove = false);

    String drawDialogText_{};
    String randLevelName_{};

    void movePieceTexture(
        Piece& piece, PointI position, bool isRandomPiece = false, bool isEatenPiece = false,
        bool isSecondBoard = false
    );

    void onTouchesMovePieceTexture(
        Piece& piece, PointI clickedPos, bool isOpponent = false, bool isRandomPiece = false,
        bool isEatenPiece = false, bool isSecondBoard = false
    );

    PointI convertPiecePosition(PointI position, bool blackRandomPiecesPutting = false);

    bool checkFinder(
        bool myKingInCheckFinder = false, bool isForTest = false, bool isForTestingAllPieces = false
    );

public:
    TouchesInfo touches_begin_info_, touches_brick_last_move_;
    bool touchesBegan_{};
    bool touchesMoved_{};
    bool touches_dropped_{};
    bool touches_double_{};
    int touches_status_{};
    bool isPremoveEatenPiece_ = false;

    void onTouchDown(TouchA info) override;
    void onTouchMove(TouchA info) override;
    void onTouchUp(TouchA info) override;

public:
    bool isMate = false;
    bool isMateEngineStatus_ = false;
    bool isDraw = false;

public:
    void eatPiecesFunc(Piece& eatenPiece, bool isTransformFigure = false);
    void movePiecesFunc(
        int activePlayerId, PointI from, PointI to, bool isRandGroup = false, int groupIdx = {},
        bool isTransformedPiece = false, bool eatenKingDashMode = false, bool eatenPiece = false
    );
    void checkPiecesFunc();

    bool redClockWarningPlayed_{false};
    void redClockFunc();
    void threeTimesPosRepetitionChecking();

public:
    void borderNumAndLetterDrawing(
        Rect& currentBoard, bool isOwnColorWhite = false, bool isFlippedNumAndLetts = false
    );
    void secondBoardSceneInit();

public:
    void tryingToPutRandPiecesProcess(Piece& randGroupPiece, PointI puttingPos);
    void allowedCellPrimPosAndDrawing(Piece& piece, PointI cell, int idx, GameBoard& currentBoard);
    void activeCellPropertiesSetting(Piece& piece, GameBoard& currentBoard);

public:
    DialogP disconnectingDialog_{};

    DialogP ownResignSuggestionDialog_{};
    DialogP opponentResignSuggestionDialog_{};
    DialogP ownDrawSuggestionDialog_{};
    DialogP opponentDrawSuggestionDialog_{};

    DialogP ownDrawSuggestionResponseDialog_{};
    DialogP opponentDrawSuggestionResponseDialog_{};

    DialogP tutorialDialog_{};

    void showGameOverDialog();
    void showDrawDialog();
    void showDisconnectingDialog();

    void closeDialogs() {
        if (ownResignSuggestionDialog_)
            ownResignSuggestionDialog_->close();

        if (opponentResignSuggestionDialog_)
            opponentResignSuggestionDialog_->close();

        if (ownDrawSuggestionDialog_)
            ownDrawSuggestionDialog_->close();

        if (opponentDrawSuggestionDialog_)
            opponentDrawSuggestionDialog_->close();

        if (ownDrawSuggestionResponseDialog_)
            ownDrawSuggestionResponseDialog_->close();

        if (opponentDrawSuggestionResponseDialog_)
            opponentDrawSuggestionResponseDialog_->close();
    }

    void showResignSuggestionDialog(bool isOpponent = false);
    void showDrawSuggestionDialog(bool isOpponent = false);

    void showDrawSuggestionResponseDialog(bool isOpponent = false);

    void showTutorialDialog();

    void createDisconnectingDialog();
    void onDialogQuit();
    void afterOnDialogCancel();
    void onDialogCancel(bool isOpponentDialogs = false);
    void onDrawOfferDialogCancel();
    void onDialogResume();

    void createResignSuggestionDialog();
    void createOneDeviceResignResponseDialog();
    void createDrawSuggestionDialog();

    void createDrawSuggestionResponseDialog();

    void createTutorialDialog();

    bool wasBannerRemoved_{};
};

} // namespace chessdash
