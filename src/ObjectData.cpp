#include "ObjectData.hpp"

using ObjectData::Activeness;

bool ObjectData::m_meansHoveredOver(Activeness ac){
    return (int)ac & (int)Activeness::HOVERED_OVER == (int)Activeness::HOVERED_OVER;
}

std::string toString(ObjectData::WordState ws){
    switch(ws){
        case ObjectData::WordState::WRONG: return "WRONG";
        case ObjectData::WordState::CORRECT: return "CORRECT";
        case ObjectData::WordState::TRIED: return "TRIED";
        case ObjectData::WordState::CORRECTLY_TRIED: return "CORRECTLY_TRIED";
    }
    return "UNKNOWN_WORDSTATE: "+std::to_string((int)ws);
}

std::string toString(ObjectData::PlayerID pid){
    switch(pid){
        case ObjectData::PlayerID::PLAYER_1: return "PLAYER_1";
        case ObjectData::PlayerID::PLAYER_2: return "PLAYER_2";
        case ObjectData::PlayerID::PLAYER_3: return "PLAYER_3";
        case ObjectData::PlayerID::PLAYER_4: return "PLAYER_4";
        case ObjectData::PlayerID::PLAYER_NONE: return "PLAYER_NONE";
        case ObjectData::PlayerID::ALL_PLAYERS: return "ALL_PLAYERS";
        case ObjectData::PlayerID::DUMMY_PLAYER: return "DUMMY_PLAYER";
    }
    return "UNKNOWN_PLAYERID: "+std::to_string((int)pid);
}

std::string toString(ObjectData::GameObjectID id){
    switch(id){
        case ObjectData::GameObjectID::ANY_GAME_OBJECT_ID: return "ANY_GAME_OBJECT_ID";
        case ObjectData::GameObjectID::DUMMY_GAME_OBJECT_ID: return "DUMMY_GAME_OBJECT_ID";
        case ObjectData::GameObjectID::NO_GAME_OBJECT_ID: return "NO_GAME_OBJECT_ID";
        case ObjectData::GameObjectID::ANONYMOUS_GAME_OBJECT_ID: return "ANONYMOUS_GAME_OBJECT_ID";
    }
    return "GAME_OBJECT_ID: "+std::to_string((int)id);
}

std::string toString(ObjectData::State state){
    switch(state){
        case ObjectData::State::NOT_YET_COMMITTED: return "NOT_YET_COMMITTED";
        case ObjectData::State::COMMITTED: return "COMMITTED";
        case ObjectData::State::ERROR: return "ERROR";
        case ObjectData::State::NOT_READY: return "NOT_READY";
    }
    return "UNKNOWN_STATE: "+std::to_string((int)state);
}

std::string toString(ObjectData::ScaleID id){
    switch(id){
        case ObjectData::ScaleID::ANY_SCALE_ID: return "ANY_SCALE_ID";
        case ObjectData::ScaleID::DUMMY_SCALE_ID: return "DUMMY_SCALE_ID";
        case ObjectData::ScaleID::NO_SCALE_ID: return "NO_SCALE_ID";
        case ObjectData::ScaleID::ANONYMOUS_SCALE_ID: return "ANONYMOUS_SCALE_ID";
    }
    return "SCALE_ID: "+std::to_string((int)id);
}

std::string toString(ObjectData::VersionNumber vn){
    switch(vn){
        case ObjectData::VersionNumber::DUMMY_VERSION: return "DUMMY_VERSION";
        case ObjectData::VersionNumber::ERROR_VERSION: return "ERROR_VERSION";
        case ObjectData::VersionNumber::UNKNOWN_VERSION: return "UNKNOWN_VERSION";
    }
    return "VERSION_NUMBER: "+std::to_string((int)vn);
}

std::string toString(ObjectData::ExplainableSetValue esv){
    return "EXSET_" + std::to_string((int)esv);
}

std::string toString(ObjectData::Activeness act){
    std::string result;
    if(static_cast<int>(act) & static_cast<int>(ObjectData::Activeness::ACTIVE)) result += "ACTIVE|";
    if(static_cast<int>(act) & static_cast<int>(ObjectData::Activeness::HOVERED_OVER)) result += "HOVERED_OVER|";
    if(static_cast<int>(act) & static_cast<int>(ObjectData::Activeness::LOCKED)) result += "LOCKED|";
    if(static_cast<int>(act) & static_cast<int>(ObjectData::Activeness::ACTIVENESS_ERROR)) result += "ACTIVENESS_ERROR|";
    if(static_cast<int>(act) & static_cast<int>(ObjectData::Activeness::LOST)) result += "LOST|";
    if(result.empty()) 
        if(static_cast<int>(act) == 0) 
            result = "ZERO";
        else 
            result = "UNKNOWN ACTIVENESS: " + std::to_string(static_cast<int>(act));
    else result.pop_back(); // Remove the trailing '|'
    return result;
}



ObjectData::GameObjectID operator++(ObjectData::GameObjectID& id, int unused){//Post-increment
    unused = static_cast<int>(id) + 1;
    id = static_cast<ObjectData::GameObjectID>(unused);
    return static_cast<ObjectData::GameObjectID>(unused);
}

ObjectData::GameObjectID& operator++(ObjectData::GameObjectID& id){//Pre-increment
    id = static_cast<ObjectData::GameObjectID>(static_cast<int>(id) + 1);
    return id;
}

bool isValid(ObjectData::GameObjectID id){
    return static_cast<int>(id) >= 0;
}

bool match(ObjectData::GameObjectID id, ObjectData::GameObjectID other){
    if(id == ObjectData::GameObjectID::NO_GAME_OBJECT_ID || id == ObjectData::GameObjectID::DUMMY_GAME_OBJECT_ID || other == ObjectData::GameObjectID::NO_GAME_OBJECT_ID || other == ObjectData::GameObjectID::DUMMY_GAME_OBJECT_ID){
        return false;
    }
    if(id == ObjectData::GameObjectID::ANY_GAME_OBJECT_ID || other == ObjectData::GameObjectID::ANY_GAME_OBJECT_ID){
        return true;
    }
    if(id == ObjectData::GameObjectID::ANONYMOUS_GAME_OBJECT_ID || other == ObjectData::GameObjectID::ANONYMOUS_GAME_OBJECT_ID){
        return false; //ANONYMOUS_GAME_OBJECT_ID is a special case that does only match with ANY_GAME_OBJECT_ID.
    }
    return id == other;
}

bool match(ObjectData::ScaleID id, ObjectData::ScaleID other){
    if(id == ObjectData::ScaleID::NO_SCALE_ID || id == ObjectData::ScaleID::DUMMY_SCALE_ID || other == ObjectData::ScaleID::NO_SCALE_ID || other == ObjectData::ScaleID::DUMMY_SCALE_ID){
        return false;
    }
    if(id == ObjectData::ScaleID::ANY_SCALE_ID || other == ObjectData::ScaleID::ANY_SCALE_ID){
        return true;
    }
    if(id == ObjectData::ScaleID::ANONYMOUS_SCALE_ID || other == ObjectData::ScaleID::ANONYMOUS_SCALE_ID){
        return false; //ANONYMOUS_SCALE_ID is a special case that does only match with ANY_SCALE_ID.
    }
    return id == other;
}

bool match(ObjectData::VersionNumber vn, ObjectData::VersionNumber other){
    if(vn == ObjectData::VersionNumber::DUMMY_VERSION || vn == ObjectData::VersionNumber::ERROR_VERSION || vn == ObjectData::VersionNumber::UNKNOWN_VERSION ||
       other == ObjectData::VersionNumber::DUMMY_VERSION || other == ObjectData::VersionNumber::ERROR_VERSION || other == ObjectData::VersionNumber::UNKNOWN_VERSION){
        return false;
    }
    return vn == other;
}

