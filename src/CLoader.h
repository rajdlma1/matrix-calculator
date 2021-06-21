/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include <string>
#include <iostream>
#include <algorithm>
#include <sstream>
#include "ECommand.h"

/**
 * This class loads line from user and Parse commands.
 */
class CLoader {
private:
    /**
    * Check if iStringStream is in the end.
    *
    * @param iss Checked iStringStream.
    *
    * @return True if iss is in the end otherwise false
    */
    bool EndCheck(std::istringstream &iss);

    /**
     * Read name of variable after command VIEW.
     *
     * @param iss IStringStream.
     *
     * @return Checks rightness of command pattern.
     */
    bool ReadNameOfVar(std::istringstream &iss);

public:
    /**
    * Loaded line from user
    */
    std::string m_line;

    /**
    * Command type parsed from line
    */
    ECommand m_command; // get set in ParseLine

    /**
    * Variable name read with View command
    */
    std::string m_varName; // name of Variable that is used with WIEW command

    CLoader() = default;

    /**
    * Gets line from user
    */
    void GetLine();

    /**
    * Try Parse command if no match, let this line parse as expression.
    */
    void ParseCommand();
};


