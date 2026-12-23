#include "Scale.hpp"
#include "ScaleElement.hpp"

using ObjectData::ScaleData;
using ObjectData::ScaleValue;
using ObjectData::State;
using ObjectData::ScaleID;

ScaleID nextScaleID = ScaleID::SCALEID_1;

Scale::Scale(std::string above, std::string below, Svalue selection): m_data{above, below, selection}
{
    m_data.scaleID = nextScaleID;
    nextScaleID = (ScaleID) ((int) nextScaleID + 1);
}

Scale::Scale(const ScaleData& data, ScaleID id): m_data(data){
    if(id != ScaleID::ANONYMOUS_SCALE_ID && id != ScaleID::ANY_SCALE_ID && id != ScaleID::DUMMY_SCALE_ID && id != ScaleID::NO_SCALE_ID){
        m_data.scaleID = id;
    }
    else{
        if(data.scaleID != ScaleID::ANONYMOUS_SCALE_ID && data.scaleID != ScaleID::ANY_SCALE_ID && data.scaleID != ScaleID::DUMMY_SCALE_ID && data.scaleID != ScaleID::NO_SCALE_ID){
            m_data.scaleID = data.scaleID;
        }
        else{
            m_data.scaleID = nextScaleID;
            nextScaleID = (ScaleID) ((int) nextScaleID + 1);
        }
    }
}

Scale::~Scale(){}

std::string Scale::m_textAt(Svalue where){
    int iwhere = (int) where, imax = (int) m_data.maxValue, imin = (int) m_data.minValue;
    
    if(iwhere > imax || iwhere < imin - FURTHER_SCALE_BUTTONS_COUNT){
        return "";
    }
    if(where == m_scaleValueForCommitting())
        return "Commit!";
    if(where == m_scaleValueForUndoing())
        return "Undo!";

    std::string firstHalf = std::to_string(iwhere) + ": ", secondHalf = "";
    
    if(iwhere == imax)
        secondHalf = m_data.above;
    if(iwhere == imin)
        secondHalf = m_data.below;

    return firstHalf + secondHalf;
}

bool Scale::m_contains(ScaleValue sv){
    int imax = (int) m_data.maxValue, imin = (int) m_data.minValue, isv = (int) sv;
    if(imax>= isv && imin <= isv)
        return true;
    else return false;
}

ErrorCode Scale::m_commit(){
    switch(m_data.state){
        case State::COMMITTED: return ErrorCode::ALREADY_COMMITTED;
        case State::NOT_YET_COMMITTED:
        if(!m_contains(m_data.selection)){
            if(m_data.selection == Svalue::SCALE_NO_VALUE){
                return ErrorCode::INVALID_COMMIT;
            }
        }
            m_data.state = State::COMMITTED;
            return ErrorCode::SUCCESS;
        case State::ERROR:
            return ErrorCode::FAILURE;
        default: throw std::runtime_error("Inexplicable scale value while committing");
    }
}

ErrorCode Scale::m_undo(){
    switch(m_data.state){
        case State::COMMITTED: return ErrorCode::ALREADY_COMMITTED;
        case State::NOT_YET_COMMITTED:
            if(m_contains(m_data.selection)){
                m_data.selection = Svalue::SCALE_NO_VALUE;
                return ErrorCode::SUCCESS;
            }
            return ErrorCode::INVALID_REDOING;
        case State::ERROR:
            return ErrorCode::FAILURE;
        default: throw std::runtime_error("Inexplicable scale value while undoing");
    }
}

ErrorCode Scale::m_select(ScaleValue newVal){
    switch(m_data.state){
    case State::COMMITTED: return ErrorCode::ALREADY_COMMITTED;
    case State::NOT_YET_COMMITTED:
        if(m_contains(newVal)){
            m_data.selection = newVal;
            return ErrorCode::SUCCESS;
        }
        return ErrorCode::INVALID_SCALE_SELECTION;
    case State::ERROR:
        return ErrorCode::FAILURE;
    default: throw std::runtime_error("Inexplicable value in the scale before undoing");
    }
}

std::string toString(ObjectData::ScaleValue val){
    if(val == Svalue::SCALE_NO_VALUE){
        return "SCALE_NO_VALUE";
    }
    if(val == Svalue::DUMMY_VALUE){
        return "SCALE_DUMMY_VALUE";
    }
    std::string str = "SCALE_" + std::to_string((int) val);
    return str;
}

ErrorCode Scale::m_setState(ObjectData::State newState){
    if(newState != ObjectData::State::NOT_READY && newState != ObjectData::State::ERROR && newState != ObjectData::State::COMMITTED && newState != ObjectData::State::NOT_YET_COMMITTED){
        return ErrorCode::INVALID_STATE;
    }
    if(m_data.state == ObjectData::State::ERROR){
        return ErrorCode::FAILURE;
    }
    if(m_data.state == ObjectData::State::COMMITTED){
        return ErrorCode::ALREADY_COMMITTED;
    }
    m_data.state = newState;
    return ErrorCode::OK;
}