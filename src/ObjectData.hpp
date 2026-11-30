#ifndef OBJECT_DATA_HPP
#define OBJECT_DATA_HPP
#pragma once

#include <String>
#include <SDL2/SDL.h>

namespace ObjectData{
 enum class State{ZERO = 0, COMMITTED = 1, NOT_YET_COMMITTED = 0, NOT_READY = 2, ERROR = 4}; 
    enum class ScaleValue{SCALE_COMMIT = -111, SCALE_UNDO = -222, SCALE_NO_VALUE = -333, SCALE_STANDARD_COMMIT = -1, SCALE_STANDARD_UNDO = -2, SCALE_0 = 0, SCALE_CANONICAL_START = 0, SCALE_1 = 1, SCALE_2 = 2, SCALE_3 = 3, SCALE_4 = 4, SCALE_CANONICAL_END = 4,
    NOT_CLICKED = -4, CLICKING_CONFLICT = -5, DUMMY_VALUE = -6
    }; //One tile below the scale, there's an undo button. Two tiles below, there's a commit button.
    struct ScaleData{//Members: above, below, selection, minValue, maxValue, state
        std::string above;
        std::string below;
        ScaleValue selection = ScaleValue::SCALE_NO_VALUE;
        ScaleValue minValue = ScaleValue::SCALE_0;
        ScaleValue maxValue = ScaleValue::SCALE_CANONICAL_END;
        State state = State::NOT_YET_COMMITTED;
        bool coincidesWith(const ScaleData& other, bool selectionImportant = true) const{
            return (above == other.above) && (below == other.below) && (selection == other.selection || !selectionImportant) && (minValue == other.minValue) && (maxValue == other.maxValue) && (state == other.state);
        }
    };
    enum class Activeness{
        ZERO = 0, ACTIVE = 1, HOVERED_OVER = 2, HOVERED_OVER_AND_ACTIVE = HOVERED_OVER | ACTIVE, PASSIVE = 0, HOVERED_OVER_AND_PASSIVE = HOVERED_OVER | PASSIVE, FORBIDDEN = 4, PERMANENTLY_SELECTED = ACTIVE | FORBIDDEN, ACTIVENESS_ERROR = 8, SECRET = 16, SECRETLY_ACTIVE = SECRET | ACTIVE, SECRETLY_PASSIVE = SECRET | PASSIVE, LOST = 32
    };
    enum class WordState{ZERO = 0,WRONG = 0, CORRECT = 1, TRIED = 2, WRONG_AND_TRIED = WRONG | TRIED, CORRECTLY_TRIED = CORRECT | TRIED};
    bool m_meansHoveredOver(Activeness ac);
    enum ExplainableSetValue{EXSET_0 = 0, EXSET_NONE = -30, EXSET_1 = 1, EXSET_2 = 2, EXSET_3 = 3, EXSET_4=4,EXSET_5=5, EXSET_6=6, EXSET_7=7, EXSET_8=8, EXSET_9=9, EXSET_10=10, EXSET_11=11, EXSET_12=12, EXSET_13=13, EXSET_14=14, EXSET_15=15, EXSET_16=16, EXSET_17=17, EXSET_18=18, EXSET_19=19, EXSET_20 = 20, EXSET_21 = 21, EXSET_22 = 22, EXSET_23 = 23, EXSET_24 = 24, EXSET_25 = 25, EXSET_ERROR = -200};
    struct Explainable{
        std::string word;
        ObjectData::WordState state;
    };
    enum class PlayerID{PLAYER_NONE = 0, PLAYER_1 = 1, PLAYER_2 = 2, PLAYER_3 = 3, PLAYER_4 = 4, ALL_PLAYERS = -1, DUMMY_PLAYER = -2};
    enum class GameObjectType{SCALE_ELEMENT, EXPLAINABLE_SET_ELEMENT, CLASSIC_UNHOVERABLE_BUTTON, HOVERABLE_BUTTON, PLAYER_STATE_INDICATING_ELEMENT};
    enum class GameObjectID{DUMMY_GAME_OBJECT_ID = -2, NO_GAME_OBJECT_ID = -1};

}
std::string toString(ObjectData::Activeness ac);
std::string toString(ObjectData::WordState ws);
std::string toString(ObjectData::PlayerID pid);
bool isValid(ObjectData::GameObjectID id); //This equates to checking if the ID is non-negative
ObjectData::Activeness operator|(ObjectData::Activeness a, ObjectData::Activeness b);
ObjectData::WordState operator|(ObjectData::WordState a, ObjectData::WordState b);
ObjectData::Activeness operator&(ObjectData::Activeness a, ObjectData::Activeness b);
ObjectData::WordState operator&(ObjectData::WordState a, ObjectData::WordState b);
ObjectData::GameObjectID& operator++(ObjectData::GameObjectID& id);//Pre-increment
ObjectData::GameObjectID operator++(ObjectData::GameObjectID& id, int unused);//Post-increment


#endif