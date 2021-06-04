/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <iostream>
#include <algorithm>
#include "CLoader.h"

using namespace std;


void CLoader::GetLine() {
    std::getline(std::cin, m_line, '\n');
    std::string parsed;
    auto it = m_line.begin();
    for (; it != m_line.end(); it++) {
        if (*it != ' ' && *it != '\t') {
            parsed.push_back(*it);
        }
    }
    m_line = parsed;
}

void CLoader::ParseLine() {
    if (m_line == "load")
        m_command = ECommand::LOAD;
    else if (m_line == "save")
        m_command = ECommand::SAVE;
    else if (m_line == "exit")
        m_command = ECommand::EXIT;
    else if (m_line == "info")
        m_command = ECommand::INFO;
    else
        m_command = ECommand::SOLVE;
}