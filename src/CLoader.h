/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include <string>
#include "ECommand.h"

class CLoader {
private:
    void RemoveExtraSpaces();
public:
    std::string m_line;  // get set in GetLine
    ECommand m_command; // get set in ParseLine

    CLoader() = default;

    void GetLine();     // read line from user

    void ParseLine();   // try to parse m_line into the command
};


