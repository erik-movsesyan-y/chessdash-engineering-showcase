#include "game_screen.h"
#include "gui.h"
#include "app.h"
#include <res.h>

#include <monetization.h>

#include <multiplayer/multiplayer_client.h>

namespace chessdash {

PrimP GameScreen::tutorialFingerPrim{};

void GameScreen::onStart() {
    Sfx::play(SoundsRes::GameStart);

    if (Ads::isBannerVisible()) {
        if (mode->opponent.status == PlayerStatus::OneDevice && mode->isDoubleBoard) {
            Monetization::removeBanner();
            wasBannerRemoved_ = true;
        }
    }

    if (mode->opponent.status != PlayerStatus::User) {
        mode->loadLevel();
    }

    if (mode->opponent.status != PlayerStatus::User) {
        auto lm = LevelsManager::instance();

        if (mode->formationIdx < 0)
            mode->formationIdx = M::random.indexInt(lm->package_.level.size());

        if (mode->isSolverMode) {
            genLevelInfo_ = &lm->getFormation(0);
            animationMoveTimestamp_ = App::timestamp() + animationMoveDuration_;
        } else {
            genLevelInfo_ = &lm->getFormation(mode->formationIdx);
        }
        randLevelName_ = genLevelInfo_->levelName;
    }

    if (mode->opponent.status == PlayerStatus::User) {
        chosenTimeSecond_ = mode->own.second;

        if (mode->own.increase != 0 && !mode->isDashMode) {
            plusSecond_ = mode->own.increase;
        }

        ownSeconds_ = chosenTimeSecond_;
        opponentSeconds_ = chosenTimeSecond_;

        isPlusTimeGame_ = true;

    } else {
        mode->opponent.second = mode->own.second;

        chosenTimeSecond_ = mode->own.second;

        if (mode->own.increase != 0 && !mode->isDashMode) {
            plusSecond_ = mode->own.increase;
        }

        ownSeconds_ = chosenTimeSecond_;
        opponentSeconds_ = chosenTimeSecond_;

        isPlusTimeGame_ = true;
    }

    std::cout << "mode->randLevelName_" << randLevelName_ << std::endl;
    mode->randLevelName_ = randLevelName_;

    if (mode->opponent.status == PlayerStatus::OneDevice && mode->isDashMode) {
        oneDeviceWithDashMode = true;
    }

    if (mode->opponent.status == PlayerStatus::StockFish && mode->isDashMode) {
        vsCompWithDashMode = true;
    }

    if (mode->opponent.status == PlayerStatus::OneDevice || oneDeviceWithDashMode) {
        mode->flipPiecesStatus = true;
    }

    if (mode->opponent.status != PlayerStatus::StockFish || vsCompWithDashMode) {
        mode->isTimerStatus = true;
    }

    if (mode->isSolverMode) {
        mode->flipPiecesStatus = false;
        mode->isTimerStatus = true;
    }

    createScene();

#if MANGL_MULTIPLAYER
    if (mode->opponent.status == PlayerStatus::User) {
        MultiplayerClient* client_ = GameMode::instance()->client;

        client_->onMatch = [this](auto packet) {
            if (packet->isMatchCountdown()) {
            }
            if (packet->isMatchBegin()) {
            }
        };

        client_->onGame = [this](auto packet) {
            auto ownKey = mode->client->getPlayerKey();
            if (mode->client->getPlayerKey() != packet->to)
                return;

            isPremoveTransformedPawnEatenOppFigure_ = false;

            if (packet->message == "R") {
                activePlayerId_ = packet->from;
                gameOverFunc(false, false, true);
                return;
            }
            if (packet->message == "D") {
                activePlayerId_ = packet->from;
                showDrawSuggestionResponseDialog(false);
                return;
            }
            if (packet->message == "A") {
                activePlayerId_ = packet->from;
                gameOverFunc(false, false, false, true);
                return;
            }
            if (packet->message == "C") {
                activePlayerId_ = packet->from;
                gameOverFunc();
                return;
            }
            if (packet->message == "P") {
                activePlayerId_ = packet->to;
                gameOverFunc(false, true);
                return;
            }

            if (packet->message == "T") {
                gameOverDrawFunc("Draw by Repetition");
                return;
            }

            packetReceivedOneMainPieceMoveOnBoard_ = false;

            if (packet->message == "skipped") {
                if (packet->text == "E") {
                    changeTimerOnOff(true);
                    gameOverFunc(false, true);
                } else if (premovePiecePosStart_ && premovePiecePosEnd_) {
                    if (moveColorStatus_ == mode->own.color) {
                        afterOnePieceMoveStartingPremoveProcess(mode->opponent.color, true);
                    } else {
                        afterOnePieceMoveStartingPremoveProcess(mode->own.color, true);
                    }
                }
            }

            if (packet->text == "randGroup") {
                std::vector<Piece>* gameScreenRandGroup{};

                if (mode->own.playerId == packet->who) {
                    if (firstPlayerRandomPiecesGroupVectorIndex_ <
                        game.playersArr[0].randomPiecesContainer.size()) {
                        gameScreenRandGroup =
                            &(game.playersArr[0]
                                  .randomPiecesContainer[firstPlayerRandomPiecesGroupVectorIndex_]);
                    } else {
                        gameScreenRandGroup = nullptr;
                    }
                } else {
                    if (secondPlayerRandomPiecesGroupVectorIndex_ <
                        game.playersArr[1].randomPiecesContainer.size()) {
                        gameScreenRandGroup =
                            &(game.playersArr[1]
                                  .randomPiecesContainer[secondPlayerRandomPiecesGroupVectorIndex_]
                            );
                    } else {
                        gameScreenRandGroup = nullptr;
                    }
                }

                if (gameScreenRandGroup == nullptr)
                    return;

                int idx = 0;
                int count = 0;
                Piece* piece{};
                while (idx < packet->elements.size()) {
                    for (auto& randGroup: *gameScreenRandGroup) {
                        if (packet->elements[idx].relativePosition == randGroup.relativePos) {
                            if (count == 0) {
                                piece = &randGroup;
                            }
                            movingPiecesGroup_[idx].pos = randGroup.pos;
                            movingPiecesGroup_[idx].color = randGroup.color;
                            movingPiecesGroup_[idx].type = randGroup.type;
                            movingPiecesGroup_[idx].relativePos = randGroup.relativePos;
                            movingPiecesGroup_[idx].status = randGroup.status;
                            movingPiecesGroup_[idx].updateType(randGroup.type);
                            flipPiecesSpecificWay(
                                movingPiecesGroup_[idx], FlipDirection::Vert, false
                            );
                            count++;
                            break;
                        }
                    }
                    idx++;
                }

                if (count == packet->elements.size()) {
                    auto to = packet->positionI;
                    auto from = packet->secondPositionI;
                    to = convertPiecePosition(to);
                    from = convertPiecePosition(from);

                    packetReceivedOnProcessStatus_ = true;
                    if (piece) {
                        activePlayerId_ = packet->from;
                        movePieceGroup(*piece, to, moveColorStatus_, from, true);
                    }
                    packetReceivedOnProcessStatus_ = false;
                }
            } else {
                auto from = packet->element.position;
                auto to = packet->positionI;

                from = convertPiecePosition(from);
                to = convertPiecePosition(to);

                for (auto& piece: game.pieces) {
                    bool isCorrect = false;
                    if (piece.type == (PieceType)packet->element.type ||
                        packet->text == "transformedPawn") {
                        isCorrect = true;
                    }
                    if (piece.pos == from && isCorrect) {
                        if (mode->isDashMode) {
                            clearAllActiveCellColor();
                        }

                        fillOneCellColor(piece.color, from);
                        packetReceivedOnProcessStatus_ = true;
                        activePlayerId_ = packet->from;
                        if (packet->text == "transformedPawn") {
                            if (eatenFigureFromPremovedTrasnformedPawn_) {
                                if (premovePiecePosEnd_ ==
                                        eatenFigureFromPremovedTrasnformedPawnPos_ &&
                                    eatenFigureFromPremovedTrasnformedPawn_->pos.x == 0 &&
                                    eatenFigureFromPremovedTrasnformedPawn_->pos.y == 0) {
                                    eatenFigureFromPremovedTrasnformedPawn_->pos =
                                        eatenFigureFromPremovedTrasnformedPawnPos_;
                                    eatenFigureFromPremovedTrasnformedPawn_ = nullptr;
                                    eatenFigureFromPremovedTrasnformedPawnPos_ = {0, 0};
                                    isPremoveTransformedPawnEatenOppFigure_ = true;
                                }
                            }

                            char type = {};
                            switch ((PieceType)packet->element.type) {
                            case PieceType::Knight: type = 'N'; break;
                            case PieceType::Bishop: type = 'B'; break;
                            case PieceType::Queen: type = 'Q'; break;
                            case PieceType::Rook: type = 'R'; break;
                            default: break;
                            }
                            if (type) {
                                if (packet->message == "eatenKing") {
                                    packetReceivedEatenKingDashMode_ = true;
                                } else if (packet->message == "eatenPiece") {
                                    packetReceivedEatenPiece_ = true;
                                }
                                packetReceivedOneMainPieceMoveOnBoard_ = true;
                                movePiece(piece, to, type, false);
                            }
                        } else {
                            if (eatenFigureFromPremovedTrasnformedPawn_) {
                                if (premovePiecePosEnd_ ==
                                        eatenFigureFromPremovedTrasnformedPawnPos_ &&
                                    eatenFigureFromPremovedTrasnformedPawn_->pos.x == 0 &&
                                    eatenFigureFromPremovedTrasnformedPawn_->pos.y == 0) {
                                    eatenFigureFromPremovedTrasnformedPawn_->pos =
                                        eatenFigureFromPremovedTrasnformedPawnPos_;
                                    eatenFigureFromPremovedTrasnformedPawn_ = nullptr;
                                    eatenFigureFromPremovedTrasnformedPawnPos_ = {0, 0};
                                    isPremoveTransformedPawnEatenOppFigure_ = true;
                                }
                            }
                            packetReceivedOneMainPieceMoveOnBoard_ = true;
                            movePiece(piece, to);
                        }
                        packetReceivedOnProcessStatus_ = false;
                    }
                }
            }
        };

        client_->sendMatchReady();
    }
#if 0
    if (mode->opponent.status == PlayerStatus::User) {

        mode->nearbyClient->errorSignal = [this](PeerKey peerKey, ErrorInfo err) {
            apl::println("Error: %s", err.text);
            finishFlag_ = true;
        };

        mode->nearbyClient->peerStateSignal = [this](PeerKey, PeerState state) {
            apl::println("Connection Status: %c", (char)state);

            if (PeerState::Connected == state) {
                clientConnected_ = true;
            } else {
                clientConnected_ = false;
            }
        };

        mode->nearbyClient->dataReceivedSignal = [this](PeerKey, DataParamA data) { checkPeer(data); };
    }
#endif

#endif
}

void GameScreen::onPause() {
    gamePaused_ = true;
}

void GameScreen::onBack() {
    if (gameOver_)
        return;
    ownResignSuggestionDialog_->run();
}

void GameScreen::onResume() {
    gamePaused_ = false;
    justResumed_ = true;
}

void GameScreen::onRelease() {
    Monetization::processEvent(MonetizationEvent::GameQuit);

    if (wasBannerRemoved_) {
        wasBannerRemoved_ = false;
        Monetization::showBanner();
    }

    Sfx::play(SoundsRes::GameEnd);

    engineRandGroupsTestingPending_ = true;
    workerThreadFinish_ = true;
    workerThreadCv_.notify_one();
    if (workerThread_.joinable())
        workerThread_.join();
}

uint64_t GameScreen::getCurrentTimer() {
    using std::chrono::duration_cast;
    using std::chrono::milliseconds;
    using std::chrono::steady_clock;

    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void GameScreen::setReceivedEngineAnswer() {
    if (receivedEngineAnswer_) {
        MDebugFunc("Received called twice");
        return;
    }

    auto currentTime = getCurrentTimer();

    uint64_t minWaitTime = 1100;

    M::random.range(900, 1300, &minWaitTime);

    auto engineTime = currentTime - workerThreadBeginTime_;
    if (engineTime < minWaitTime) {
        auto delayAmount = minWaitTime - engineTime;
        MDebugFunc("Waiting for: %dms", delayAmount);
        std::this_thread::sleep_for(std::chrono::milliseconds(delayAmount));
    }

    receivedEngineAnswer_ = true;
}

} // namespace chessdash
