/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <iostream>
#include "CHandler.h"
#include "CDenseMat.h"
#include "CSparseMat.h"

using namespace std;


bool CHandler::Handle() {
    cout << "For more information use command \"info\".\nEnter an expression or a command."<< endl;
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
                // msg "Invalid or non-existing function or operation typed, wrong cnt of parameters or bad syntax of expression"
                expression.m_exprFailInfo += "Invalid Expression: cannot be parsed"s;
                cout << expression.m_exprFailInfo<< endl;;
                return true;
            }

            if (!OperandsStringsParsedToMatrices(expression)) {
                // msg "Invalid or non-existing name of variable typed, non-parseble matrix's syntax"
                expression.m_exprFailInfo += "Invalid or non-existing name of variable typed or non-parseble matrix's syntax used in expression.\nInvalid Expression: operand can not be substituted."s;
                cout << expression.m_exprFailInfo<< endl;;
                return true;
            }
            if (!expression.Solve())
            {
                //something Went wrong with solving of expression
                /// msg "Invalid or non-existing name of variable typed, non-parseble matrix's syntax"
                expression.m_exprFailInfo += "Invalid mathematical expression, problem with dimensions or undefined expression.\nInvalid Expression: expression can not be solved."s;
                cout << expression.m_exprFailInfo << endl;
                return true;
            }

            m_log.emplace_back(m_loader.m_line);

            if (expression.m_assign)
            {
                auto it = m_variables.find(expression.m_leftSideVarName);
                if (it != m_variables.end())
                    m_variables.erase(it);
                m_variables[expression.m_leftSideVarName] = expression.GetResultMat();
                cout << expression.m_leftSideVarName << " ";
            }
            cout << "= ";
            expression.m_resultMat->Print(cout);
            cout << endl;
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
const string CHandler::c_info = {"Commands:\n "
                                 "\"exit\"\n"
                                 "\"save\"\n"
                                 "\"load\"\n"
                                 "\"variables\"\n"
                                 "\"history\"\n"
                                 "\n"
                                 "Operations:\n"
                                 "[identifier] = [identifier / matrix] + [identifier / matrix]\n"
                                 "[identifier] = [identifier / matrix] x [identifier / matrix]\n"
                                 "[identifier] = [identifier / matrix] - [identifier / matrix]\n"
                                 "[identifier] = [alpha] * [matrix]\n"
                                 "Binary functions:\n"
                                 "[identifier] = mer [identifier / matrix] [identifier / matrix]\n"
                                 "Unary functions:\n"
                                 "[identifier] = gem [identifier / matrix]\n"
                                 "[identifier] = tra [identifier / matrix]\n"
                                 "[identifier] = inv [identifier / matrix]\n"
                                 "[identifier] = spl [identifier / matrix] (RowDimension,ColDimension) [RowIndex,ColIndex]\n"
                                 "Unary functions: whitout \"=\"\n"
                                 "ran [identifier / matrix]\n"
                                 "det [identifier / matrix]\n"
};

void CHandler::Info() {
    cout << c_info << endl;
}
