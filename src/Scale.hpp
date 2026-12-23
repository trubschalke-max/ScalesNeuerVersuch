#ifndef SCALE_HPP
#define SCALE_HPP
#include<string>
#include"ErrorCode.hpp"
#include<map>
#include<SDL2/SDL.h>
#include "GameObject.hpp"
#include "ObjectData.hpp"

class Scale: public ObjectData::Versionable{
public: 
private:
    ObjectData::ScaleData m_data;
    
    public:
    Scale(std::string above, std::string below, ObjectData::ScaleValue selection = ObjectData::ScaleValue::SCALE_NO_VALUE);
    Scale(const ObjectData::ScaleData& data, ObjectData::ScaleID id = ObjectData::ScaleID::ANONYMOUS_SCALE_ID); //If the id is not specified via data or id, it will be automatically assigned to the next available scale ID. If the id is specified, that id will be taken. If both are specified, id will win.
    virtual ~Scale();
    const ObjectData::ScaleData& m_Data() const{return m_data;}
    
    ErrorCode m_select(ObjectData::ScaleValue newValue); 
    ErrorCode m_commit(); //This will make the current selection final. Most notably, the state will be set to COMMITTED. In case it was committed already, it returns ALREADY_COMMITTED. In case nothing was selected, it returns INVALID_COMMIT. If state was ERROR  before, FAILURE is returned.
    ErrorCode m_undo(); //This will undo the previous selection.In case it was committed already, it returns ALREADY_COMMITTED. In case nothing was selected, it returns INVALID_COMMIT. If state was ERROR  before, FAILURE is returned.
    std::string m_textAt(ObjectData::ScaleValue nr);
    ObjectData::ScaleValue m_scaleValueForCommitting(){return (ObjectData::ScaleValue) ((int) m_data.minValue - 1);}
    ObjectData::ScaleValue m_scaleValueForUndoing(){return (ObjectData::ScaleValue) ((int) m_data.minValue - 2);}
    bool m_contains(ObjectData::ScaleValue sv); //Returns true on any value between the minimum and maximum of the regular scale values (excluding further buttons, like m_scaleValueForCommitting() and m_scaleValueForUndoing())

    ErrorCode m_setState(ObjectData::State newState); //Sets the state of the scale. Possible return values: OK, FAILURE, INVALID_STATE, ALREADY_COMMITTED
    friend nlohmann::json to_json(const Scale& scale);
};

typedef ObjectData::ScaleValue Svalue;

nlohmann::json to_json(const Scale& scale);


#endif // SCALE_HPP