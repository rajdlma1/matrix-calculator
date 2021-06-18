/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <iostream>
#include "CHandler.h"
#include "CDenseMat.h"
#include "CSparseMat.h"

using namespace std;


bool CHandler::Handle() {
    m_loader.GetLine();
    m_loader.ParseCommand();

    switch (m_loader.m_command){
        case ECommand::EXIT:
            return false;
        case ECommand::LOAD:    //load last state of variable history and history of solved expressions
//todo            Load();             // message about loading result
            return true;
        case ECommand::SAVE:    //save variable history and history of solved expressions
//todo            Save();     // message about saving result
            return true;
        case ECommand::INFO:    // show info about every command and description how to execute it
            Info();
            return true;
        case ECommand::VIEW:
//todo            View();
            return true;
        default:                // start evaluation of expression

            CExpression expression;

            if( !expression.ParseExpression( m_loader.m_line )) // m_line is possible to parse
            {
                //invalid Operation or invalid input was given
                /// msg "Invalid or non-existing function or operation typed, wrong cnt of parameters or bad syntax of expression"
                return true;
            }

            if (!OperandsStringsParsedToMatrices(expression)) {
                /// msg "Invalid or non-existing name of variable typed, non-parseble matrix's syntax"
                return true;
            }
            if (!expression.Solve())
            {
                //something Went wrong with solving of expression
                /// msg "Invalid or non-existing name of variable typed, non-parseble matrix's syntax"
                return true;
            }

            m_log.emplace_back(expression.GetResultMat());

            if (expression.m_assign)
            {
                auto it = m_variables.find(expression.m_leftSideVarName);
                if (it != m_variables.end())
                    m_variables.erase(it);
                m_variables[expression.m_leftSideVarName] = expression.GetResultMat();
            }

//todo            Print(expression.GetResultMat());
            return true;
    }
}

bool CHandler::OperandsStringsParsedToMatrices(CExpression& expr) {
    for (const auto& str: expr.m_operandsString){
        auto it = m_variables.find(str);
        if (it != m_variables.end()) {
            expr.m_operands.push_back(it->second);
        }
        else{
            shared_ptr<CMatrix> nowCreated;
            if (!CreateMat(expr, str, nowCreated))
                return false;
            expr.m_operands.emplace_back(move(nowCreated));
        }
    }
    return true;

}

 bool CHandler::CreateMat(CExpression& expr, const std::string &str, std::shared_ptr<CMatrix>& matPtr) {
    size_t nNotNull = 0;
    vector<vector<double>> numbers;
    if (!expr.ParseMatrix(str, numbers, nNotNull))
        return false;
        //              nRows              nCols
    if (nNotNull >= (numbers.size() * numbers[0].size())/3)
        matPtr = make_shared<CDenseMat>(numbers);
    else
        matPtr = make_shared<CSparseMat>(numbers);
    return true;
}
//todo better info message
 const string CHandler::c_info = {"HelloWorld\n LetsGetStartedWithInfo."};

void CHandler::Info() {
    cout << c_info << endl;
}
