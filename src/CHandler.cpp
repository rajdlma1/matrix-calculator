/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CHandler.h"
using namespace std;


bool CHandler::Handle() {
    m_loader.GetLine();
    m_loader.ParseCommand();
    /*todo m_loader.ParseLine();*/

    switch (m_loader.m_command) {
        case ECommand::EXIT:
            return false;
        case ECommand::LOAD:   //load last state of variable history and history of solved expressions
            Print(ECommand::LOAD, Load());     // message about loading result
            return true;
        case ECommand::SAVE:   //save variable history and history of solved expressions
            Print(ECommand::SAVE, Save() );     // message about saving result
            return true;
        case ECommand::INFO:   // show info about every command and description how to execute it
            Info();
            return true;
        default:                // start evaluation of expression

            CExpression expression;

            if( !expression.ParseExpression(m_loader.m_line )) // m_line is possible to parse
            {
                //invalid Operation or invalid input was given
            }
            if (!expression.Solve())
            {
                //something Went wrong with solving of expression
            }

            m_log.emplace_back(expression.GetResultMat());

            if (expression.m_newVar)
            {
                m_variables.insert(expression.GetResultMat());
                expression.m_newVar = false;
            }

            Print(expression.GetResultMat());
            return true;
    }
}
