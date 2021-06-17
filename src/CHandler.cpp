/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CHandler.h"
using namespace std;


bool CHandler::Handle() {
    m_loader.GetLine();
    m_loader.ParseCommand();

    switch (m_loader.m_command){
        case ECommand::EXIT:
            return false;
        case ECommand::LOAD:    //load last state of variable history and history of solved expressions
            Load();             // message about loading result
            return true;
        case ECommand::SAVE:    //save variable history and history of solved expressions
            Save();     // message about saving result
            return true;
        case ECommand::INFO:    // show info about every command and description how to execute it
            Info();
            return true;
        case ECommand::VIEW:
            View();
            return true;
        default:                // start evaluation of expression

            CExpression expression;

            if( !expression.ParseExpression( m_loader.m_line )) // m_line is possible to parse
            {
                //invalid Operation or invalid input was given
                /// msg "Invalid or non-existing function or operation typed, wrong cnt of parameters or bad syntax of expression"
                return false;
            }

            if (!OperandsStringsParsedToMatrices(expression)) {
                /// msg "Invalid or non-existing name of variable typed, non-parseble matrix's syntax"
                return false;
            }
            if (!expression.Solve())
            {
                //something Went wrong with solving of expression
                /// msg "Invalid or non-existing name of variable typed, non-parseble matrix's syntax"
                return false;
            }

            m_log.emplace_back(expression.GetResultMat());

            if (expression.m_assign)
            {
                m_variables.insert(expression.GetResultMat());
            }

            Print(expression.GetResultMat());
            return true;
    }
}

bool CHandler::OperandsStringsParsedToMatrices(CExpression& expr) {
    size_t i = 0;
    for (const auto& str: expr.m_operandsString){
        auto it = m_variables.find(str);
        if (it != m_variables.end())
            expr.m_operands.push_back(it->second);
        else{
            expr.ParseMatrix(str)
        }
    }

}
