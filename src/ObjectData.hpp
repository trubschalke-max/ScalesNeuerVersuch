#ifndef OBJECT_DATA_HPP
#define OBJECT_DATA_HPP
#pragma once

#include <String>
#include <SDL2/SDL.h>
#include "sdltypes.h"
#include "nlohmann/json_fwd.hpp"

namespace ObjectData{
    enum class VersionNumber{VERSION_1 = 1, VERSION_2 = 2, VERSION_3 = 3, VERSION_4 = 4, VERSION_5 = 5, VERSION_6 = 6, VERSION_7 = 7, VERSION_8 = 8, VERSION_9 = 9, DUMMY_VERSION = -1, ERROR_VERSION = -2, UNKNOWN_VERSION = -3};
    class Versionable{
    protected:
        ObjectData::VersionNumber m_version = ObjectData::VersionNumber::VERSION_1;
        virtual ~Versionable() = default;
    public:
        Versionable() = default;
        ObjectData::VersionNumber m_Version() const{return m_version;}
        void m_setVersion(ObjectData::VersionNumber version){m_version = version;}
    };
 enum class State{ZERO = 0, COMMITTED = 1, NOT_YET_COMMITTED = 0, NOT_READY = 2, ERROR = 4}; 
    enum class ScaleValue{SCALE_COMMIT = -111, SCALE_UNDO = -222, SCALE_NO_VALUE = -333, SCALE_STANDARD_COMMIT = -1, SCALE_STANDARD_UNDO = -2, SCALE_0 = 0, SCALE_CANONICAL_START = 0, SCALE_1 = 1, SCALE_2 = 2, SCALE_3 = 3, SCALE_4 = 4, SCALE_CANONICAL_END = 4,
    NOT_CLICKED = -4, CLICKING_CONFLICT = -5, DUMMY_VALUE = -6
    }; //One tile below the scale, there's an undo button. Two tiles below, there's a commit button.
     enum class ScaleID{ANONYMOUS_SCALE_ID = -4, ANY_SCALE_ID = -3, DUMMY_SCALE_ID = -2, NO_SCALE_ID = -1, SCALEID_0 = 0, SCALEID_1 = 1, SCALEID_2 = 2, SCALEID_3 = 3, SCALEID_4 = 4, SCALEID_5 = 5, SCALEID_6 = 6, SCALEID_7 = 7, SCALEID_8 = 8, SCALEID_9 = 9, SCALEID_10 = 10};
       struct ScaleData{//Members: above, below, selection, minValue, maxValue, state
        std::string above;
        std::string below;
        ScaleValue selection = ScaleValue::SCALE_NO_VALUE;
        ScaleValue minValue = ScaleValue::SCALE_0;
        ScaleValue maxValue = ScaleValue::SCALE_CANONICAL_END;
        State state = State::NOT_YET_COMMITTED;
        ScaleID scaleID = ScaleID::ANONYMOUS_SCALE_ID;
        bool coincidesWith(const ScaleData& other, bool selectionImportant = true) const{
            return (above == other.above) && (below == other.below) && (selection == other.selection || !selectionImportant) && (minValue == other.minValue) && (maxValue == other.maxValue) && (state == other.state);
        }//This function checks if the current scale data coincides with another scale data, ignoring the selection if not important. It returns true if they coincide, false otherwise. It does not take into account the version number.
    };
    enum class Activeness{
        ZERO = 0, ACTIVE = 1, HOVERED_OVER = 2, HOVERED_OVER_AND_ACTIVE = HOVERED_OVER | ACTIVE, PASSIVE = 0, HOVERED_OVER_AND_PASSIVE = HOVERED_OVER | PASSIVE, FORBIDDEN = 4, LOCKED = FORBIDDEN, PERMANENTLY_SELECTED = ACTIVE | FORBIDDEN, ACTIVENESS_ERROR = 8, SECRET = 16, SECRETLY_ACTIVE = SECRET | ACTIVE, SECRETLY_PASSIVE = SECRET | PASSIVE, LOST = 32
    };
    enum class WordState{ZERO = 0,WRONG = 0, CORRECT = 1, TRIED = 2, WRONG_AND_TRIED = WRONG | TRIED, CORRECTLY_TRIED = CORRECT | TRIED};
    bool m_meansHoveredOver(Activeness ac);
    enum ExplainableSetValue{EXSET_0 = 0, EXSET_NONE = -30, EXSET_1 = 1, EXSET_2 = 2, EXSET_3 = 3, EXSET_4=4,EXSET_5=5, EXSET_6=6, EXSET_7=7, EXSET_8=8, EXSET_9=9, EXSET_10=10, EXSET_11=11, EXSET_12=12, EXSET_13=13, EXSET_14=14, EXSET_15=15, EXSET_16=16, EXSET_17=17, EXSET_18=18, EXSET_19=19, EXSET_20 = 20, EXSET_21 = 21, EXSET_22 = 22, EXSET_23 = 23, EXSET_24 = 24, EXSET_25 = 25, EXSET_ERROR = -200};
    struct Explainable{//Fields: word, state. Method: coincidesWith
        std::string word;
        ObjectData::WordState state;
        bool coincidesWith(const Explainable& other, WordState irrelevantStates = WordState::ZERO) const{
            return (word == other.word) && (state | irrelevantStates) == (other.state | irrelevantStates);
        }//This function checks if the current explainable coincides with another explainable, ignoring the specified irrelevant states. It returns true if they coincide, false otherwise. It does not take into account the version number.
    };
    struct ScaleSelection{
        ScaleValue scaleValue = ScaleValue::DUMMY_VALUE;
        ScaleID scaleID = ScaleID::ANY_SCALE_ID;
        ScaleSelection(ScaleValue sv, ScaleID si) : scaleValue(sv), scaleID(si){}
        ScaleSelection(ScaleValue sv) : scaleValue(sv), scaleID(ScaleID::ANY_SCALE_ID){}//Sets the scale ID to SCALEID_ANY, which is a valid value. This is useful for when the scale ID is not known or not relevant. (ScaleSelection suggestions can be done via scale value and target GameObjectID alone)
        ScaleSelection() = delete;
    };
    enum class PlayerID{PLAYER_NONE = 0, PLAYER_1 = 1, PLAYER_2 = 2, PLAYER_3 = 3, PLAYER_4 = 4, ALL_PLAYERS = -1, DUMMY_PLAYER = -2};
    enum class GameObjectType{SCALE_ELEMENT, EXPLAINABLE_SET_ELEMENT, CLASSIC_UNHOVERABLE_BUTTON, HOVERABLE_BUTTON, PLAYER_STATE_INDICATING_ELEMENT};
    enum class GameObjectID{ANY_GAME_OBJECT_ID = -3, DUMMY_GAME_OBJECT_ID = -2, NO_GAME_OBJECT_ID = -1, ANONYMOUS_GAME_OBJECT_ID = -4};

}
std::string toString(ObjectData::Activeness ac);
std::string toString(ObjectData::WordState ws);
std::string toString(ObjectData::PlayerID pid);
std::string toString(ObjectData::State state);
std::string toString(ObjectData::ScaleID id);
std::string toString(ObjectData::GameObjectID id);
std::string toString(ObjectData::VersionNumber vn);
std::string toString(ObjectData::ScaleValue val);
std::string toString(ObjectData::ExplainableSetValue esv)
;

bool isValid(ObjectData::GameObjectID id); //This equates to checking if the ID is non-negative
ObjectData::GameObjectID& operator++(ObjectData::GameObjectID& id);//Pre-increment
ObjectData::GameObjectID operator++(ObjectData::GameObjectID& id, int unused);//Post-increment
bool match(ObjectData::GameObjectID id, ObjectData::GameObjectID other);//Returns true if the two IDs are equal, or if either of them is ANY_GAME_OBJECT_ID. In case of NO_GAME_OBJECT_ID, ANONYMOUS_GAME_OBJECT_ID or DUMMY_GAME_OBJECT_ID, it will return false, even if both IDs are the same. Only ANY_GAME_OBJECT_ID and ANONYMOUS_GAME_OBJECT_ID as a combination will return true
bool match(ObjectData::ScaleID id, ObjectData::ScaleID other);//Returns true if the two IDs are equal, or if either of them is ANY_SCALE_ID. In case of NO_SCALE_ID, ANONYMOUS_SCALE_ID or DUMMY_SCALE_ID, it will return false, even if both IDs are the same. Only ANY_SCALE_ID and ANONYMOUS_SCALE_ID as a combination will return true
bool match(ObjectData::VersionNumber vn, ObjectData::VersionNumber other);//Returns true if the two version numbers are equal, and both are concrete (i.e., not DUMMY_VERSION, ERROR_VERSION, or UNKNOWN_VERSION).
inline bool canBeConcreteInstance(ObjectData::GameObjectID id){return (int) id > 0;}
inline bool canBeConcreteInstance(ObjectData::ScaleID id){return (int) id > 0;}
inline ObjectData::VersionNumber operator++(ObjectData::VersionNumber& vn){//Pre-increment
    if(vn == ObjectData::VersionNumber::DUMMY_VERSION || vn == ObjectData::VersionNumber::ERROR_VERSION){
        return vn;
    }
    vn = static_cast<ObjectData::VersionNumber>(static_cast<int>(vn) + 1);
    return vn;
}
inline ObjectData::VersionNumber operator++(ObjectData::VersionNumber& vn, int unused){//Post-increment
    ObjectData::VersionNumber old = vn;
    ++vn;
    return old;
}

nlohmann::json to_json(const ObjectData::ScaleID& id);
nlohmann::json to_json(const ObjectData::GameObjectID& id);
nlohmann::json to_json(const ObjectData::VersionNumber& vn);
nlohmann::json to_json(const ObjectData::Activeness& ac);
nlohmann::json to_json(const ObjectData::WordState& ws);
nlohmann::json to_json(const ObjectData::PlayerID& pid);
nlohmann::json to_json(const ObjectData::ExplainableSetValue& esv);
nlohmann::json to_json(const ObjectData::ScaleData& rd);
nlohmann::json to_json(ObjectData::ScaleValue val);

#endif
