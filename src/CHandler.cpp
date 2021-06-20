/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <iostream>
#include <fstream>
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
            if (expression.m_operation == EOperation::RANK || expression.m_operation == EOperation::DETERMINANT)
                cout << expression.m_resultNumber;
            else
                expression.m_resultMat->Print(cout);
            cout << endl << endl;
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
void CHandler::Info()const  {
    cout << c_info << endl;
}

void CHandler::View()const {
    for (const auto &record :m_variables) {
        cout << record.first << " = ";
        record.second->Print(cout);
        cout << endl;
    }
}

const string CHandler::c_saveFile = {"savefile.dat"};

const string CHandler::c_info = {"\tCommands:\n"
                                 "\"exit\"\n"
                                 "\"save\"\n"
                                 "\"load\"\n"
                                 "\"view\"\n"
                                 "\"history\"\n"
                                 "\n"
                                 "\tOperations:\n"
                                 "[identifier] = [identifier / matrix] + [identifier / matrix]\n"
                                 "[identifier] = [identifier / matrix] x [identifier / matrix]\n"
                                 "[identifier] = [identifier / matrix] - [identifier / matrix]\n"
                                 "[identifier] = [alpha] * [matrix]\n"
                                 "\tBinary functions:\n"
                                 "[identifier] = mer [identifier / matrix] [identifier / matrix]\n"
                                 "\tUnary functions:\n"
                                 "[identifier] = gem [identifier / matrix]\n"
                                 "[identifier] = tra [identifier / matrix]\n"
                                 "[identifier] = inv [identifier / matrix]\n"
                                 "[identifier] = spl [identifier / matrix] (RowDimension,ColDimension) [RowIndex,ColIndex]\n"
                                 "\tUnary functions: whitout \"=\"\n"
                                 "ran [identifier / matrix]\n"
                                 "det [identifier / matrix]\n"
};

void CHandler::Save() {
    fstream ofs (c_saveFile, ios::out);

    if (ofs.fail())
    {
        cout << c_saveFile << " cannot be opened, save impossible";
        return;
    }

    for (const auto & element: m_variables)
    {
        ofs << element.first << ' ';
        element.second->Write(ofs);
        ofs << endl;
    }
    ofs.close();
}

void CHandler::Load() {
    fstream ifs (c_saveFile, ios::in);
    if (ifs.fail())
    {
        cout << c_saveFile << " cannot be opened, load impossible";
        return;
    }
    map<string,shared_ptr<CMatrix>> tmpVariables;
    string line, varName, matType;
    while (getline(ifs,line,'\n'))
    {
        vector<vector<double>>tmpMat;
        istringstream iss (line);
        iss >> matType >> varName;
        if (!ParseMat(iss, matType, tmpMat)) {
            cout << c_saveFile << " is broken, load impossible";
            return;
        }
        AddToTmpVariables(tmpVariables, varName, tmpMat);
    }
    MergeVariables(tmpVariables);
}

bool CHandler::ParseMat(std::istringstream &iss, const std::string &matType, std::vector<std::vector<double>> & tmpMat) {
    if (matType != "D" && matType != "S")
        return false;

    iss >> lParFirst;
    if (ParseDMat(iss, tmpMat))


}
