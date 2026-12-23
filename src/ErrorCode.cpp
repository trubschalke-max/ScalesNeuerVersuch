#include "ErrorCode.hpp"

std::string toString(ErrorCode code){
    switch(code){
        case ErrorCode::NOTHING_HAPPENED: return "NOTHING_HAPPENED";
        case ErrorCode::OK: return "OK";
        case ErrorCode::SUCCESS: return "SUCCESS";
        case ErrorCode::MERELY_VISUAL_IMPLICATIONS: return "MERELY_VISUAL_IMPLICATIONS";
        case ErrorCode::IGNORE_THIS: return "IGNORE_THIS";
        case ErrorCode::FAILURE: return "FAILURE";
        case ErrorCode::INVALID_SCALE_SELECTION: return "INVALID_SCALE_SELECTION";
        case ErrorCode::INVALID_COMMIT: return "INVALID_COMMIT";
        case ErrorCode::ALREADY_COMMITTED: return "ALREADY_COMMITTED";
        case ErrorCode::INVALID_REDOING: return "INVALID_REDOING";
        case ErrorCode::DRAWING_OVERSHOT_WINDOW: return "DRAWING_OVERSHOT_WINDOW";
        case ErrorCode::DRAWING_CONFLICT: return "DRAWING_CONFLICT";
        case ErrorCode::INVALID_NODE_NUMBER: return "INVALID_NODE_NUMBER";
        case ErrorCode::INVALID_BUTTON_TYPE: return "INVALID_BUTTON_TYPE";
        case ErrorCode::NODE_NOT_INITTED: return "NODE_NOT_INITTED";
        case ErrorCode::GAMEMAIN_NOT_INITTED: return "GAMEMAIN_NOT_INITTED";
        case ErrorCode::EVENT_CREATION_FAIL: return "EVENT_CREATION_FAIL";
        case ErrorCode::ALREADY_REGISTERED: return "ALREADY_REGISTERED";
        case ErrorCode::INVALID_REORDERING_BUTTON: return "INVALID_REORDERING_BUTTON";
        case ErrorCode::REORDERING_IN_THE_SAME_ORDER: return "REORDERING_IN_THE_SAME_ORDER";
        case ErrorCode::TRIGGER_NAME_EMPTY: return "TRIGGER_NAME_EMPTY";
        case ErrorCode::TRIGGER_NAME_WRONG: return "TRIGGER_NAME_WRONG";
        case ErrorCode::SDL_RENDERER_NULL: return "SDL_RENDERER_NULL";
        case ErrorCode::NOT_YET_IMPLEMENTED: return "NOT_YET_IMPLEMENTED";
        case ErrorCode::THERE_IS_NO_STANDARD_NAME: return "THERE_IS_NO_STANDARD_NAME";
        case ErrorCode::NULLPOINTER_EXCEPTION: return "NULLPOINTER_EXCEPTION";
        case ErrorCode::DUPLICATE_LIST_INSERTION: return "DUPLICATE_LIST_INSERTION";
        case ErrorCode::FONT_OPENING_FAIL: return "FONT_OPENING_FAIL";
        case ErrorCode::WRONG_SIZE_OF_BUTTONS_VECTOR: return "WRONG_SIZE_OF_BUTTONS_VECTOR";
        case ErrorCode::INVALID_RECT: return "INVALID_RECT";
        case ErrorCode::NULL_DRAWING_IN_EVENT_HANDLER: return "NULL_DRAWING_IN_EVENT_HANDLER";
        case ErrorCode::NOT_ACTUALLY_CLICKED: return "NOT_ACTUALLY_CLICKED";
        case ErrorCode::DRAWING_MUST_NOT_HANDLE_EVENTS: return "DRAWING_MUST_NOT_HANDLE_EVENTS";
        case ErrorCode::SCALE_BUTTON_REFRESHING_FAIL: return "SCALE_BUTTON_REFRESHING_FAIL";
        case ErrorCode::TOO_BIG_RECT: return "TOO_BIG_RECT";
        case ErrorCode::PUTTING_INTO_EFFECT_NOT_POSSIBLE: return "PUTTING_INTO_EFFECT_NOT_POSSIBLE";
        case ErrorCode::MULTIPLE_CORRECT_VALUES: return "MULTIPLE_CORRECT_VALUES";
        case ErrorCode::NO_CORRECT_VALUE: return "NO_CORRECT_VALUE";
        case ErrorCode::MULTIPLE_SUGGESTIONS: return "MULTIPLE_SUGGESTIONS";
        case ErrorCode::INVALID_WORD_SELECTION: return "INVALID_WORD_SELECTION";
        case ErrorCode::CORRECT_WORD_ALREADY_SELECTED: return "CORRECT_WORD_ALREADY_SELECTED";
        case ErrorCode::WORD_ALREADY_TRIED: return "WORD_ALREADY_TRIED";
        case ErrorCode::CORRECT_WORD_WAS_JUST_SELECTED: return "CORRECT_WORD_WAS_JUST_SELECTED";
        case ErrorCode::INVALID_DRAWING_ID: return "INVALID_DRAWING_ID";
        case ErrorCode::DUPLICATE_DRAWING_ID: return "DUPLICATE_DRAWING_ID";
        case ErrorCode::EVENT_HANDLING_NOT_REDIRECTED: return "EVENT_HANDLING_NOT_REDIRECTED";
        case ErrorCode::REMOVAL_OF_NONEXISTENT_VALUE: return "REMOVAL_OF_NONEXISTENT_VALUE";
        case ErrorCode::OLD_ROUND_NOT_KILLED: return "OLD_ROUND_NOT_KILLED";
        case ErrorCode::NO_CURRENT_ROUND: return "NO_CURRENT_ROUND";
        case ErrorCode::EMPTY_SUGGESTION: return "EMPTY_SUGGESTION";
        case ErrorCode::MULTIPLE_SUGGESTION_ITEMS_AT_ONCE: return "MULTIPLE_SUGGESTION_ITEMS_AT_ONCE";
        case ErrorCode::EMPTY_BUTTON_ELEMENT_INSIDE_THE_SUGGESTION: return "EMPTY_BUTTON_ELEMENT_INSIDE_THE_SUGGESTION";
        case ErrorCode::EVENT_HANDLER_NULL: return "EVENT_HANDLER_NULL";
        case ErrorCode::EVENT_HANDLER_ALREADY_INITIALIZED: return "EVENT_HANDLER_ALREADY_INITIALIZED";
        case ErrorCode::PLAYERS_ALREADY_INITIALIZED: return "PLAYERS_ALREADY_INITIALIZED";
        case ErrorCode::INVALID_PLAYER_INDEX: return "INVALID_PLAYER_INDEX";
        case ErrorCode::SHOULD_NOT_UPDATE_GUESSING_PLAYER: return "SHOULD_NOT_UPDATE_GUESSING_PLAYER";
        case ErrorCode::GUESSING_PLAYER_IS_EXPLAINING_PLAYER: return "GUESSING_PLAYER_IS_EXPLAINING_PLAYER";
        case ErrorCode::WEIRD_SCALE_DATA: return "WEIRD_SCALE_DATA";
        case ErrorCode::INVALID_PLAYER_FOR_SCALE: return "INVALID_PLAYER_FOR_SCALE";
        case ErrorCode::INVALID_PLAYER_FOR_SELECTED_WORD: return "INVALID_PLAYER_FOR_SELECTED_WORD";
        case ErrorCode::BUTTON_ELEMENT_PRESENT: return "BUTTON_ELEMENT_PRESENT";
        case ErrorCode::INVALID_SELECTED_WORD: return "INVALID_SELECTED_WORD";
        case ErrorCode::SCALES_NOT_COMMITTED: return "SCALES_NOT_COMMITTED";
        case ErrorCode::INVALID_PLAYER_ID: return "INVALID_PLAYER_ID";
        case ErrorCode::NO_PLAYERS_AVAILABLE: return "NO_PLAYERS_AVAILABLE";
        case ErrorCode::PLEASE_CLEAR_RECIPES: return "PLEASE_CLEAR_RECIPES";
        case ErrorCode::GAME_OBJECT_CREATION_FAILED: return "GAME_OBJECT_CREATION_FAILED";
        case ErrorCode::OBJECT_NOT_IN_QUEUE: return "OBJECT_NOT_IN_QUEUE";
        case ErrorCode::INVALID_STATE: return "INVALID_STATE";
        case ErrorCode::NO_EXPLAINABLE_SET: return "NO_EXPLAINABLE_SET";
        case ErrorCode::OUT_OF_BOUNDS: return "OUT_OF_BOUNDS";
        case ErrorCode::NO_EXPLAINING_PLAYER: return "NO_EXPLAINING_PLAYER";
        case ErrorCode::NO_GUESSING_PLAYER: return "NO_GUESSING_PLAYER";
        case ErrorCode::EXPLAINING_AND_GUESSING_PLAYER_COINCIDE: return "EXPLAINING_AND_GUESSING_PLAYER_COINCIDE";
        case ErrorCode::NO_SCALES_AVAILABLE: return "NO_SCALES_AVAILABLE";
        case ErrorCode::MULTIPLE_HANDLINGS_OF_SUGGESTION: return "MULTIPLE_HANDLINGS_OF_SUGGESTION";
        case ErrorCode::IRRELEVANT_SUGGESTION: return "IRRELEVANT_SUGGESTION";
        case ErrorCode::NO_POINTS_COMPUTED: return "NO_POINTS_COMPUTED";
        case ErrorCode::NONEMPTY_WORD: return "NONEMPTY_WORD";
        case ErrorCode::WORD_POOL_NOT_FOUND: return "WORD_POOL_NOT_FOUND";
        case ErrorCode::WORD_POOL_EMPTY: return "WORD_POOL_EMPTY";
        case ErrorCode::TOO_SMALL_WORD_POOL: return "TOO_SMALL_WORD_POOL";
        case ErrorCode::INVALID_HOWMANY_ARGUMENT: return "INVALID_HOWMANY_ARGUMENT";
        case ErrorCode::INVALID_ODD_NUMBER_OF_WORD_REQUESTS: return "INVALID_ODD_NUMBER_OF_WORD_REQUESTS";
        case ErrorCode::WORD_PAIR_POOL_NAME_FOR_WORD_POOL: return "WORD_PAIR_POOL_NAME_FOR_WORD_POOL";
        case ErrorCode::WORD_POOL_NAME_FOR_WORD_PAIR: return "WORD_POOL_NAME_FOR_WORD_PAIR";
        case ErrorCode::FILE_ALREADY_OPEN: return "FILE_ALREADY_OPEN";
        case ErrorCode::FILE_NOT_FOUND: return "FILE_NOT_FOUND";
        case ErrorCode::FILE_NOT_OPEN: return "FILE_NOT_OPEN";
        case ErrorCode::REPEATED_RETRIEVAL: return "REPEATED_RETRIEVAL";
        case ErrorCode::DUPLICATE_LOAD_NOT_ALLOWED: return "DUPLICATE_LOAD_NOT_ALLOWED";
        case ErrorCode::INVALID_WORDS_FORMAT: return "INVALID_WORDS_FORMAT";
        case ErrorCode::GENERAL_LOADING_ERROR: return "GENERAL_LOADING_ERROR";
        case ErrorCode::GENERAL_FILE_ERROR: return "GENERAL_FILE_ERROR";
        case ErrorCode::NO_WORD_POOLS_IN_FILE: return "NO_WORD_POOLS_IN_FILE";
        case ErrorCode::EMPTY_WORD_POOL_IN_FILE: return "EMPTY_WORD_POOL_IN_FILE";
        case ErrorCode::SHALL_NOT_DRAW: return "SHALL_NOT_DRAW";
        case ErrorCode::EMPTY_EVENT_QUEUE: return "EMPTY_EVENT_QUEUE";
        case ErrorCode::DRAWING_NOT_ASSOCIATED_WITH_EVENT: return "DRAWING_NOT_ASSOCIATED_WITH_EVENT";
        case ErrorCode::INVALID_VERSION: return "INVALID_VERSION";
        case ErrorCode::INVALID_GAME_OBJECT_ID: return "INVALID_GAME_OBJECT_ID";
        case ErrorCode::NO_GAME_OBJECT_ID: return "NO_GAME_OBJECT_ID";
        case ErrorCode::INVALID_SCALE_ID: return "INVALID_SCALE_ID";
        case ErrorCode::NO_SCALE_ID: return "NO_SCALE_ID";
        case ErrorCode::WEIRD_NEGATIVE_SCALE_ID: return "WEIRD_NEGATIVE_SCALE_ID";
        case ErrorCode::UNKNOWN_SCALE_ID: return "UNKNOWN_SCALE_ID";
        case ErrorCode::NO_SCALE_DATA: return "NO_SCALE_DATA";
        case ErrorCode::NO_SUGGESTION_LEFT: return "NO_SUGGESTION_LEFT";
        default: std::string tmp = "ERROR_CODE_NUMBER: ";        
        tmp.append(std::to_string((int) code));
        return tmp.c_str();
    }
}

std::ostream& operator<<(std::ostream& os, const ErrorCode& ec){return os<<toString(ec);}
void checkForError(ErrorCode newEC, ErrorCode& oldEC){if(oldEC == ErrorCode::OK) oldEC = newEC;}
void checkForError(int newEC, ErrorCode& oldEC){checkForError((ErrorCode)newEC, oldEC);}


void ErrorHandling::checkForErrorHierarchy(ErrorCode newEC, ErrorCode& oldEC, ErrorList hierarchy){
    for(ErrorCode ec: hierarchy){
        if(newEC == ec){
            return;
        }
        if(oldEC == ec){
            oldEC = newEC;
        }
    }
}
void ErrorHandling::checkForErrorStandardHierarchy(ErrorCode newEC, ErrorCode& oldEC){
    checkForErrorHierarchy(newEC, oldEC, standardErrorHierarchy());
}

ErrorList ErrorHandling::standardErrorHierarchy(){return std::vector<ErrorCode>({ErrorCode::NOTHING_HAPPENED, ErrorCode::OK, ErrorCode::IGNORE_THIS, ErrorCode::MERELY_VISUAL_IMPLICATIONS, ErrorCode::SHALL_NOT_DRAW});}

void checkIfSomethingHappened(ErrorCode newEC, ErrorCode& oldEC){if(oldEC == ErrorCode::NOTHING_HAPPENED) oldEC = newEC;}
