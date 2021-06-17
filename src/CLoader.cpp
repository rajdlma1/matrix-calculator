/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <iostream>
#include <algorithm>
#include <sstream>
#include "CLoader.h"

using namespace std;


void CLoader::GetLine() {
    std::getline(std::cin, m_line, '\n');
    /*RemoveExtraSpaces();*/
}

void CLoader::ParseCommand() {
    istringstream iss (m_line);
    string command;
    iss >> command;

    if (command == "load" && EndCheck(iss))
        m_command = ECommand::LOAD;
    else if (command == "save" && EndCheck(iss) )
        m_command = ECommand::SAVE;
    else if (command == "exit" && EndCheck(iss))
        m_command = ECommand::EXIT;
    else if (command == "info" && EndCheck(iss))
        m_command = ECommand::INFO;
    else if (command == "view" && ReadNameOfVar(iss))
        m_command = ECommand::VIEW;
    else
        m_command = ECommand::SOLVE;
}

/*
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
}*/

bool CLoader::EndCheck( std::istringstream & iss) {
    char c;
    iss >> c;
    return iss.eof();
}

bool CLoader::ReadNameOfVar(istringstream & iss) {
    iss >> m_varName;
    return EndCheck(iss);
}
