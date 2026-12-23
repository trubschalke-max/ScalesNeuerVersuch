#ifndef PLAYERUI_H
#define PLAYERUI_H
#pragma once

#include <string>
#include "Drawing.hpp"
#include <memory>
#include "Window.hpp"
#include <optional>

class Player;

class PlayerUI
{
    public: enum class Mode{NONE = 0, DRAW = 1, DEFAULT = DRAW};
private:
    Mode m_mode;
    Player* m_associatedPlayer;
    Drawing m_associatedDrawing; //The drawings are not meant to be accessed this way. Instead, they shall be accessed by EventHandlers. The drawings will be passed to the game, which will in turn pass bind them to the event handlers.
    std::optional<Window> m_associatedWindow;
    std::string m_playerName;
    int m_nextScaleElementX = 0; // Keeps track of the next X position for scale elements.
public:
    PlayerUI(std::string playerName, Player* player, Mode mode = Mode::DRAW);//The UI's constructor initializes the associated drawing and window for the player.
    SDL_Point m_figureOutPosition(GameObject* obj, ObjectData::GameObjectType type, bool remember = true); //This function will, if I don't engage in making further graphics, sort the scale elements from left to right and put the explainableset element below. If remember is set, it will update the next position for scale elements. (Possibly, even more in the future.)
    ~PlayerUI();
    friend class Player;
    void m_clear(); // Clears the associated drawing and resets the next scale element position.
    void m_resetRoundBasedShifts(); // Resets the next scale element position for the new round.
    inline const Mode m_Mode() const { return m_mode; }
    inline void m_setMode(Mode mode) { m_mode = mode; }
};

std::string toString(PlayerUI::Mode mode);

nlohmann::json to_json(PlayerUI::Mode mode);

#endif