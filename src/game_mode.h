#pragma once

#include <zchess/player.h>
#include <apeal/singleton.hpp>
#include <zchess/levels_manager.h>
#include <components/chess_time_info.h>

namespace chessdash {

class MultiplayerClient;
class MultiplayerServer;

enum class PacketVariant {
    Binary,
    Yaml,
    Json,
};

enum class Connectivity {
    InvalidConnectivity = 0,
    Local = 'L',
    Online = 'O',
    Nearby = 'N',
};



struct EngineDifficulty {
    int dumbSkip;
    int depth;
};



using EngineDifficultyContainer = std::vector<EngineDifficulty>;
extern EngineDifficultyContainer engineDifficulties_;
std::vector<String> buildEngineDifficultiesLabels(const EngineDifficultyContainer& edv);


struct GameModeContext {
    Player own;
    Player opponent;

    EngineDifficulty engineDifficulty{};
    //int aiLevel = {};

    int formationIdx{-1};

    int64_t activePlayerId_{};

    bool flipPiecesStatus = false;
    bool isTimerStatus = false;
    bool isDoubleBoard = false;
    bool isDashMode = false;
    bool tutorialMode{};
    bool isSolverMode = false;

    GeneralFormationInfo* genLevelInfo_{};
    String randLevelName_{};

    std::vector<Piece> pieces{};
    std::vector<std::vector<Piece>> randomPieceQueue{};

    std::vector<std::vector<Piece>> randPiecesContainer{};


    String mpServerUrl;
    String playerDisplayName = "TODO: settings";
    PacketVariant packetVariant_{PacketVariant::Yaml};


    bool animationActive{};


    void resetContext() {
        GameModeContext temp{};
        std::swap(*this, temp);
    }

};


struct GameMode: GameModeContext, apl::Singleton<GameMode> {

    void gameModeShowPiece(
        int vectorPos, PieceStatus status, PieceType type, PlayerColor color, PointI position,
        bool isMakePosConversation = true
    );

    PointI gameModeConvertPiecePosition(PointI position, bool blackRandomPiecesPutting = false);

    void loadLevel();

    void selectEngineDifficuly(const EngineDifficulty& ed) {
        engineDifficulty = ed;
    }
    void selectPlayerColor(int index);
    void unPackInfoIntoMode(Zchess* info);

    void selectGameTime(const ChessTimeInfo& ti);

    static void setDoubleBoard(bool flag) {
        instance()->isDoubleBoard = flag;
    }

    static void setDashMode(bool flag) {
        instance()->isDashMode = flag;
    }


    MultiplayerClient* client{};
    MultiplayerServer* server{};


    void reset();


};


} // namespace chessdash
