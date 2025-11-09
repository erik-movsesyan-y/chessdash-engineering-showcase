#include "game_screen.h"
#include "gui.h"
#include "app.h"

namespace chessdash {

void GameScreen::movePieceTexture(
    Piece& piece, PointI position, bool isRandomPiece, bool isEatenPiece, bool isSecondBoard
) {
    if (isEatenPiece) {
        if (piece.type == PieceType::King && piece.pos.x == 0 && piece.pos.y == 0 &&
            mode->isDashMode) {
            layout.opponentSideEatenPiecePosX = 1;
            layout.ownSideEatenPiecePosX = 1;
        }
        if (mode_->own.playerId == activePlayerId_) {
            if (piece.color == mode_->own.color && mode_->opponent.status == PlayerStatus::User) {
                if (layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim >=
                    layout.eatenPiecesShownCount_) {
                    piece.prim->clear();
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ - piece.value;
                } else {
                    if (mode_->isDoubleBoard) {
                        piece.prim->move(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.secondBoard.rect.y - layout.eatenPieceDistanceFromBoard.y,
                             layout.cellSize, layout.cellSize}
                        );
                    } else {
                        piece.prim->move(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.board.rect.y + 9 * layout.cellSize -
                                 layout.eatenPieceDistanceFromBoard.y,
                             layout.cellSize, layout.cellSize}
                        );
                    }

                    layout.opponentSideEatenPiecePosX =
                        layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim;
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ - piece.value;
                }

            } else {
                if (layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim >=
                    layout.eatenPiecesShownCount_) {
                    piece.prim->clear();
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ + piece.value;
                } else {
                    if (layout.doubleBoardMaxForPhone &&
                        !layout.doubleBoardMaxForPhoneWithoutRandPieces) {
                        piece.prim->move(
                            {game.board.rect.x + 6 * layout.cellSize + layout.cellSize / 2 +
                                 layout.cellSize * layout.ownSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.board.rect.y - 3 * layout.cellSize, layout.cellSize,
                             layout.cellSize}
                        );
                    } else if (layout.isTwoBoardsMiddleDistanceSmall_) {
                        piece.prim->move(
                            {game.board.rect.x + game.board.rect.w + layout.cellSize / 2 +
                                 layout.cellSize * layout.ownSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.board.rect.y + game.board.rect.h +
                                 layout.eatenPieceDistanceFromBoard.y * 2 - layout.cellSize,
                             layout.cellSize, layout.cellSize}
                        );
                    } else {
                        piece.prim->move(
                            {game.board.rect.x + layout.cellSize * layout.ownSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.board.rect.y + (mode_->isDoubleBoard ? 9 : 0) * layout.cellSize -
                                 layout.eatenPieceDistanceFromBoard.y,
                             layout.cellSize, layout.cellSize}
                        );
                    }
                    layout.ownSideEatenPiecePosX =
                        layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim;
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ + piece.value;
                }
            }

            piece.prim->resize(
                {layout.cellSize / layout.eatenPiecePrimResize.w,
                 layout.cellSize / layout.eatenPiecePrimResize.h}
            );
        }
        if (mode_->opponent.playerId == activePlayerId_) {

            if (piece.color == mode_->opponent.color &&
                mode_->opponent.status == PlayerStatus::User) {
                if (layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim >=
                    layout.eatenPiecesShownCount_) {
                    piece.prim->setVisible(false);
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ + piece.value;
                } else {
                    piece.prim->move(
                        {game.board.rect.x + layout.cellSize * layout.ownSideEatenPiecePosX -
                             layout.eatenPieceDistanceFromBoard.x,
                         game.board.rect.y + (mode_->isDoubleBoard ? 9 : 0) * layout.cellSize -
                             layout.eatenPieceDistanceFromBoard.y,
                         layout.cellSize, layout.cellSize}
                    );
                    layout.ownSideEatenPiecePosX =
                        layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim;
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ + piece.value;
                }
            } else {
                if (layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim >=
                    layout.eatenPiecesShownCount_) {
                    piece.prim->setVisible(false);
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ - piece.value;
                } else {
                    if (layout.doubleBoardMaxForPhone &&
                        !layout.doubleBoardMaxForPhoneWithoutRandPieces) {
                        piece.prim->move(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.secondBoard.rect.top() + 4 * layout.cellSize -
                                 piece.prim->getTexture().h(),
                             layout.cellSize, layout.cellSize}
                        );
                        flipPiecesSpecificWay(piece, FlipDirection::Vert, true);
                    } else if (mode_->isDoubleBoard) {
                        piece.prim->move(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.secondBoard.rect.y - layout.eatenPieceDistanceFromBoard.y,
                             layout.cellSize, layout.cellSize}
                        );
                        flipPiecesSpecificWay(piece, FlipDirection::Vert, true);
                    } else {
                        piece.prim->move(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x,
                             game.board.rect.y + 9 * layout.cellSize -
                                 layout.eatenPieceDistanceFromBoard.y,
                             layout.cellSize, layout.cellSize}
                        );
                    }

                    layout.opponentSideEatenPiecePosX =
                        layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim;
                    eatenPiecesValuesDifference_ = eatenPiecesValuesDifference_ - piece.value;
                }
            }

            piece.prim->resize(
                {layout.cellSize / layout.eatenPiecePrimResize.w,
                 layout.cellSize / layout.eatenPiecePrimResize.h}
            );
        }

        if (eatenPiecesValuesDifference_ > 0) {
            opponentSideEatenFiguresDifference_->clearText();

            ownSideEatenFiguresDifference_->setText("%  d%d", "+", eatenPiecesValuesDifference_);
            if (layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim <=
                layout.eatenPiecesShownCount_ + layout.distanceBetweenEatenPiecesPrim) {
                if (int(layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim) ==
                    layout.eatenPiecesShownCount_) {
                    if (layout.doubleBoardMaxForPhone &&
                        !layout.doubleBoardMaxForPhoneWithoutRandPieces) {
                        ownEatenFiguresDots_->setPos(
                            {game.board.rect.x + 6 * layout.cellSize + layout.cellSize / 2 +
                                 layout.cellSize * layout.ownSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x + layout.cellSize / 2.5,
                             game.board.rect.y - 3 * layout.cellSize}
                        );
                    } else if (layout.isTwoBoardsMiddleDistanceSmall_) {
                        ownEatenFiguresDots_->setPos(
                            {game.board.rect.x + game.board.rect.w + layout.cellSize / 2 +
                                 layout.cellSize * layout.ownSideEatenPiecePosX -
                                 layout.eatenPieceDistanceFromBoard.x + layout.cellSize / 2.5,
                             game.board.rect.y + game.board.rect.h +
                                 layout.eatenPieceDistanceFromBoard.y - 24}
                        );
                    } else {
                        ownEatenFiguresDots_->setPos(
                            {game.board.rect.x + layout.cellSize * layout.ownSideEatenPiecePosX -
                                 layout.eatenFiguresDotsPos.x,
                             game.board.rect.y + (mode_->isDoubleBoard ? 9 : 0) * layout.cellSize -
                                 layout.eatenFiguresDotsPos.y - 8}
                        );
                    }
                    ownEatenFiguresDots_->setVisible(true);
                    layout.ownSideEatenPiecePosX =
                        layout.ownSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim;
                }

                if (layout.doubleBoardMaxForPhone &&
                    !layout.doubleBoardMaxForPhoneWithoutRandPieces) {
                    ownSideEatenFiguresDifference_->setPos({
                        game.board.rect.x + 6 * layout.cellSize + layout.cellSize / 2 +
                            layout.cellSize * layout.ownSideEatenPiecePosX -
                            layout.eatenPieceDistanceFromBoard.x + 15,
                        game.board.rect.y - 3 * layout.cellSize + 8,
                    });
                } else if (layout.isTwoBoardsMiddleDistanceSmall_) {
                    ownSideEatenFiguresDifference_->setPos({
                        game.board.rect.x + game.board.rect.w + layout.cellSize / 2 +
                            layout.cellSize * layout.ownSideEatenPiecePosX -
                            layout.eatenPieceDistanceFromBoard.x + 15,
                        game.board.rect.y + game.board.rect.h +
                            layout.eatenPieceDistanceFromBoard.y - 18,
                    });
                } else {
                    ownSideEatenFiguresDifference_->setPos(
                        {game.board.rect.x + layout.cellSize * layout.ownSideEatenPiecePosX -
                             layout.eatenFiguresDotsPos.x + 5,
                         game.board.rect.y + (mode_->isDoubleBoard ? 9 : 0) * layout.cellSize -
                             layout.eatenFiguresDotsPos.y}
                    );
                }
            }
        } else if (eatenPiecesValuesDifference_ < 0) {
            ownSideEatenFiguresDifference_->clearText();

            opponentSideEatenFiguresDifference_->setText(
                "%  d%d", "+", abs(eatenPiecesValuesDifference_)
            );

            if (layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim <=
                layout.eatenPiecesShownCount_ + layout.distanceBetweenEatenPiecesPrim) {
                if (int(layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim
                    ) == layout.eatenPiecesShownCount_) {

                    if (mode_->isDoubleBoard) {
                        if (layout.doubleBoardMaxForPhone &&
                            !layout.doubleBoardMaxForPhoneWithoutRandPieces) {
                            opponentEatenFiguresDots_->setPos(
                                {game.board.rect.x +
                                     layout.cellSize * layout.opponentSideEatenPiecePosX -
                                     layout.eatenFiguresDotsPos.x,
                                 game.secondBoard.rect.top() + 3 * layout.cellSize +
                                     layout.eatenFiguresDotsPos.y + 5}
                            );
                        } else if (layout.isTwoBoardsMiddleDistanceSmall_) {
                            opponentEatenFiguresDots_->setPos(
                                {game.board.rect.x +
                                     layout.cellSize * layout.opponentSideEatenPiecePosX -
                                     layout.eatenFiguresDotsPos.x,
                                 game.secondBoard.rect.y - layout.eatenFiguresDotsPos.y + 5}
                            );
                        } else {
                            opponentEatenFiguresDots_->setPos(
                                {game.board.rect.x +
                                     layout.cellSize * layout.opponentSideEatenPiecePosX -
                                     layout.eatenFiguresDotsPos.x,
                                 game.secondBoard.rect.y - layout.eatenFiguresDotsPos.y + 6}
                            );
                        }
                    } else if (mode->opponent.status == PlayerStatus::StockFish ||
                               mode->opponent.status == PlayerStatus::User) {
                        opponentEatenFiguresDots_->setPos(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenFiguresDotsPos.x,
                             game.board.rect.y + 9 * layout.cellSize -
                                 layout.eatenFiguresDotsPos.y - 8}
                        );
                    } else {
                        opponentEatenFiguresDots_->setPos(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenFiguresDotsPos.x,
                             game.board.rect.y + 9 * layout.cellSize -
                                 layout.eatenFiguresDotsPos.y + 6}
                        );
                    }

                    opponentEatenFiguresDots_->setVisible(true);
                    layout.opponentSideEatenPiecePosX =
                        layout.opponentSideEatenPiecePosX + layout.distanceBetweenEatenPiecesPrim;
                }

                if (mode_->isDoubleBoard) {
                    if (layout.doubleBoardMaxForPhone &&
                        !layout.doubleBoardMaxForPhoneWithoutRandPieces) {
                        opponentSideEatenFiguresDifference_->setPos(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenFiguresDotsPos.x + 7,
                             game.secondBoard.rect.top() + 3 * layout.cellSize +
                                 layout.eatenFiguresDotsPos.y}
                        );
                    } else if (layout.isTwoBoardsMiddleDistanceSmall_) {
                        opponentSideEatenFiguresDifference_->setPos(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenFiguresDotsPos.x + 7,
                             game.secondBoard.rect.y - layout.eatenFiguresDotsPos.y}
                        );
                    } else {
                        opponentSideEatenFiguresDifference_->setPos(
                            {game.board.rect.x +
                                 layout.cellSize * layout.opponentSideEatenPiecePosX -
                                 layout.eatenFiguresDotsPos.x + 7,
                             game.secondBoard.rect.y - layout.eatenFiguresDotsPos.y}
                        );
                    }
                } else {
                    opponentSideEatenFiguresDifference_->setPos(
                        {game.board.rect.x + layout.cellSize * layout.opponentSideEatenPiecePosX -
                             layout.eatenFiguresDotsPos.x + 7,
                         game.board.rect.y + 9 * layout.cellSize - layout.eatenFiguresDotsPos.y}
                    );
                }
            }
        } else {
            ownSideEatenFiguresDifference_->clearText();
            opponentSideEatenFiguresDifference_->clearText();
        }

    } else {

        if (isSecondBoard) {
            if (isRandomPiece) {
                if (piece.pos.y > 17) {
                    if (piece.pos.y == 18) {
                        position.y = 2;
                    } else if (piece.pos.y == 19) {
                        position.y = 1;
                    }
                    piece.prim->move(
                        {game.secondBoard.rect.x + layout.cellSize * position.x -
                             layout.doubleBoardOpponentRandPiecesPos.x,
                         game.secondBoard.rect.y + game.secondBoard.rect.h -
                             position.y * layout.doubleBoardOpponentRandPiecesPos.y,
                         layout.cellSize, layout.cellSize}
                    );
                    flipPiecesSpecificWay(piece, FlipDirection::Vert, true);
                } else {
                    piece.prim->move(
                        {game.board.rect.x + layout.cellSize * position.x +
                             layout.doubleBoardOpponentPiecesPos.x,
                         game.board.rect.y + position.y * layout.cellSize -
                             layout.doubleBoardOpponentPiecesPos.y,
                         layout.cellSize, layout.cellSize}
                    );
                }

            } else {
                piece.prim->move(
                    {game.secondBoard.rect.x + layout.cellSize * position.x - layout.cellSize,
                     game.secondBoard.rect.y + position.y * layout.cellSize - layout.cellSize,
                     layout.cellSize, layout.cellSize}
                );
                flipPiecesSpecificWay(piece, FlipDirection::Vert, true);
            }
        } else {

            Rect targetRect{
                game.board.rect.x + layout.cellSize * position.x - layout.cellSize,
                game.board.rect.y + position.y * layout.cellSize - layout.cellSize,
                layout.cellSize, layout.cellSize};

            if (mode->isSolverMode) {
                if (piece.prim->getRect().w == 0) {
                    piece.prim->move(targetRect);
                } else {
                    auto pieceRect = piece.prim->getRect();
                    pieceRect.setSize(targetRect.size());
                    piece.prim->move(pieceRect);

                    piece.moveEffect->setOffset(targetRect.position() - piece.prim->getRect().position());
                    piece.moveEffect->start();
                }
            } else {
                piece.prim->move(targetRect);
            }
        }
    }
}

void GameScreen::onTouchesMovePieceTexture(
    Piece& piece, PointI clickedPos, bool isOpponent, bool isRandomPiece, bool isEatenPiece,
    bool isSecondBoard
) {
    if (isOpponent) {
        if (mode_->isDoubleBoard) {

            piece.prim->move(Point{
                clickedPos.x - layout.cellSize / 2 + (piece.pos.x - obj.pos.x) * layout.cellSize,
                clickedPos.y - layout.cellSize / 2 -
                    (piece.relativePos.y - clickedPieceRelativePosY_) * layout.cellSize
            });
        } else {
            piece.prim->move(Point{
                clickedPos.x - layout.cellSize / 2 + (piece.pos.x - obj.pos.x) * layout.cellSize,
                clickedPos.y - layout.cellSize / 2 -
                    (piece.relativePos.y - clickedPieceRelativePosY_) * layout.cellSize
            });
        }
    } else {
        piece.prim->move(Point{
            clickedPos.x - layout.cellSize / 2 + (piece.pos.x - obj.pos.x) * layout.cellSize,
            clickedPos.y - layout.cellSize / 2 +
                (piece.relativePos.y - clickedPieceRelativePosY_) * layout.cellSize
        });
    }
}

} // namespace chessdash
