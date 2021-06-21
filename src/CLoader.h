/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include <string>
#include <iostream>
#include <algorithm>
#include <sstream>
#include "ECommand.h"

class CLoader {
private:
    bool EndCheck( std::istringstream &);
    bool ReadNameOfVar( std::istringstream &);

public:
    std::string m_line;  // get set in GetLine
    ECommand m_command; // get set in ParseLine
    std::string m_varName; // name of Variable that is used with WIEW command

    CLoader() = default;

    void GetLine();     // read line from user

    void ParseCommand();   // try to parse m_line into the command
};


