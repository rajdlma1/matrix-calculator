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
        case ECommand::LOAD:    //load last state of variables and
            Load();
            return true;
        case ECommand::SAVE:    //save variables and
            Save();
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
                expression.m_exprFailInfo += "Invalid Expression: cannot be parsed"s;
                cout << expression.m_exprFailInfo<< endl;;
                return true;
            }

            if (!OperandsStringsParsedToMatrices(expression)) {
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

void CHandler::View() {
    if (!m_loader.m_varName.empty())
    {
        auto it = m_variables.find(m_loader.m_varName);
        if (it != m_variables.end())
            ViewVar(*it);
        else
            cout << "Unknown Variable"<< endl;
        m_loader.m_varName.clear();
    }
    else {
        for (const auto& record: m_variables)
            ViewVar(record);
    }
    cout << endl;
}

const string CHandler::c_saveFile = {"savefile.dat"};

const string CHandler::c_info = {"\tCommands:\n"
                                 "\"exit\"\n"
                                 "\"save\"\n"
                                 "\"load\"\n"
                                 "\"view\"\n"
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
        cout << c_saveFile << " cannot be opened, save impossible"<< endl << endl;
        return;
    }

    for (const auto & element: m_variables)
    {
        ofs << element.first << ' ';
        element.second->Write(ofs);
        ofs << endl;
    }
    ofs.close();
    cout << "Saved!" << endl<< endl;
}

void CHandler::Load() {
    fstream ifs (c_saveFile, ios::in);
    if (ifs.fail())
    {
        cout << c_saveFile << " cannot be opened, load impossible" << endl<< endl;
        return;
    }
    map<string,shared_ptr<CMatrix>> tmpVariables;
    string line, varName, matType;
    while (getline(ifs,line,'\n'))
    {
        vector<vector<double>>tmpMat;
        istringstream iss (line);
        iss  >> varName >> matType;
        shared_ptr<CMatrix> resMat;
        if (!ParseMat(iss, matType, tmpMat,resMat)) {
            cout << c_saveFile << " is broken, load impossible"<< endl<< endl;
            return;
        }
        AddToTmpVariables(tmpVariables, varName,resMat);
    }
    MergeVariables(tmpVariables);
    ifs.close();

    cout << "Loaded!"<< endl<< endl;
}

bool CHandler::ParseMat(std::istringstream &iss, const std::string &matType, std::vector<std::vector<double>> & tmpMat, shared_ptr<CMatrix>& resMat) {
    char parFirst,parLast;
    iss >> parFirst;
    if (parFirst != '{')
        return false;
    if (matType == "D") {
        if (!ParseDMat(iss, tmpMat,resMat))
            return false;
    }
    else if (matType == "S" ){
            if (!ParseSMat(iss, tmpMat,resMat))
                return false;
    }
    else
        return false;
    iss >> parLast;
    return parLast =='}' && EndCheck(iss);


}

bool CHandler::EndCheck( std::istringstream & iss) {
    char c;
    iss >> c;
    return iss.eof();
}

bool CHandler::ParseDMat(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat,shared_ptr<CMatrix>& resMat) {
    char firstPar, separator = ',';
    iss >> firstPar;
    if (firstPar != '(' ) {
        return false;
    }
    while (iss.good() && separator == ',' && ReadRow(iss, tmpMat)  ) {

        iss >> separator;
    }
    resMat = make_shared<CDenseMat>(tmpMat);
    return separator == ')';
}

bool CHandler::ReadRow(istringstream& iss, vector<vector<double>> & tmpMat) {
    char firstPar = '\0', separator = ',';
    double currentNumber;
    vector<double> currentRow;

    iss >> firstPar;
    if (firstPar != '(')
        return false;
    while (iss.good() && separator == ',') {
        iss >> currentNumber >> separator;
        currentRow.emplace_back(currentNumber);
    }
    tmpMat.emplace_back(currentRow);
    if (separator != ')' || !iss.good() || currentRow.empty() || currentRow.size() != tmpMat[0].size())
        return false;
    return true;
}

bool CHandler::ParseSMat(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat,shared_ptr<CMatrix>& resMat) {
    char firstPar,secondPar,thirdPar, separator;
    int rowDim, colDim;
    iss >> firstPar >> rowDim >> separator >> colDim >> secondPar >> thirdPar;
    if (firstPar != '(' || rowDim <=0 || separator != ',' || colDim <= 0 || secondPar != ')' || thirdPar != '(')
        return false;

    size_t rowDimS= rowDim,colDimS=colDim;
    separator = ',';
    PrepareTmpMat(rowDimS,colDimS,tmpMat);
    while (iss.good() && separator == ',' && ReadElement(iss, tmpMat)  ) {

        iss >> separator;
    }
    resMat = make_shared<CSparseMat>(tmpMat);
    return separator == ')';
}

bool CHandler::ReadElement(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat) {
    char firstPar='\0', secondPar='\0', separator='\0';
    size_t lCoord=0, rCoord=0;
    double value;
    iss >> firstPar >> lCoord >> separator >> rCoord >> secondPar >> value;
    if (iss.fail() ||firstPar != '(' || secondPar != ')' || separator != ',' || lCoord >= tmpMat.size() || rCoord >= tmpMat[0].size()) {
        cout << "problem 3" <<endl;
        return false;
    }
    tmpMat[lCoord][rCoord] = value;
    return true;
}

void CHandler::PrepareTmpMat(size_t rowDim, size_t colDim, std::vector<std::vector<double>> &tmpMat) {
    tmpMat.resize(rowDim);
    for (size_t iRow = 0; iRow < rowDim; iRow++)
        tmpMat[iRow].resize(colDim);
}

void CHandler::AddToTmpVariables(map<string,shared_ptr<CMatrix>> &tmpVariables, std::string &varName,
                                 std::shared_ptr<CMatrix>&resMat) {
    auto it = tmpVariables.find(varName);
    if (it != tmpVariables.end())
        tmpVariables.erase(varName);
    tmpVariables.emplace(varName, resMat);
}

void CHandler::MergeVariables(std::map<std::string, std::shared_ptr<CMatrix>>& loadedVarialbes) {
    for(const auto & element : loadedVarialbes)
    {
        auto it = m_variables.find(element.first);
        if (it != m_variables.end())
            m_variables.erase(it);
        m_variables.emplace(element);
    }
}

void CHandler::ViewVar(const std::pair<const std::string, std::shared_ptr<CMatrix>> &mapPair) const {
    cout << mapPair.first << " = ";
    mapPair.second->Print(cout);
    cout << endl;
}

