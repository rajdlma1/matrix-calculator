/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <iostream>
#include <algorithm>
#include "CLoader.h"

using namespace std;


void CLoader::GetLine() {
    std::getline(std::cin, m_line, '\n');
    RemoveExtraSpaces();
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

void CLoader::RemoveExtraSpaces() {
    bool inString = false;
    int cnt = 0;
    auto it = m_line.begin();

    while ( it != m_line.end()){
        if (*it == ' ' || *it == '\t' )
            cnt++;
        else {
            inString = true;
            cnt = 0;
        }
        if (cnt == 2 || !inString) {
            m_line.erase(it);
            cnt--;
        } else
            it++;
    }
    if (m_line.empty())
        return;
    if (m_line[m_line.size() -1 ] == ' ' ||  m_line[m_line.size() -1 ] == '\t' )
        m_line.erase(m_line.size() - 1);
}
