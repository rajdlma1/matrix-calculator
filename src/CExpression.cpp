/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/


#include "CExpression.h"


using namespace std;

const map<EOperation, string> CExpression::c_operations = {{EOperation::ADD,         "+ "},
                                                           {EOperation::SUB,         "- "},
                                                           {EOperation::MULTIMAT,    "x "},
                                                           {EOperation::MULTIALPHA,  "* "},
                                                           {EOperation::TRANS,       "tra "},
                                                           {EOperation::INVER,       "inv "},
                                                           {EOperation::DETERMINANT, "det "},
                                                           {EOperation::RANK,        "ran "},
                                                           {EOperation::GEM,         "gem "},
                                                           {EOperation::MERGE,       "mer "},
                                                           {EOperation::SPLIT,       "spl "}};


bool CExpression::Solve() {
    switch (m_operation) {
        case EOperation::MULTIALPHA:
            return CCalculator::AlphaMultiplication(m_operands[0], m_multiplicationAlpha, m_resultMat);
        case EOperation::TRANS:
            return CCalculator::Transpose(m_operands[0], m_resultMat);
        case EOperation::ADD:
            return CCalculator::Add(m_operands[0], m_operands[1], m_resultMat);
        case EOperation::SUB:
            return CCalculator::Sub(m_operands[0], m_operands[1], m_resultMat);
        case EOperation::MULTIMAT:
            return CCalculator::MatMultiplication(m_operands[0], m_operands[1], m_resultMat);
        case EOperation::SPLIT:
            return CCalculator::Split(m_operands[0], m_rFirstCoord, m_rSecondCoord, m_rRow, m_rColumn, m_resultMat);
        case EOperation::MERGE:
            return CCalculator::Merge(m_operands[0], m_operands[1], m_resultMat);
        case EOperation::RANK:
            return CCalculator::Rank(m_operands[0], m_resultNumber);
        case EOperation::GEM:
            return CCalculator::Gem(m_operands[0], m_resultMat, m_resultNumber);
        case EOperation::DETERMINANT:
            return CCalculator::Det(m_operands[0], m_resultNumber);
        case EOperation::INVER:
            return CCalculator::Invert(m_operands[0], m_resultMat);
        case EOperation::ASSIGN:
            Assign();
            return true;
        case EOperation::UNKNOWN:
            return false;
        default:
            return false; // insoluble case return false;
    }

}

bool CExpression::ParseExpression(std::string &line) {

    size_t posAssign = line.find('=');
    if (posAssign != string::npos) {
        m_assign = true;
        if (!ParseLeftSide(line.substr(0, posAssign))) {
            // or no Variable name on the LeftSide of Assignment
            m_exprFailInfo += "No Variable on the LeftSide or your variable name is longer than one word\n"s;
            return false;
        }
        if (!ParseRightSide(line.substr(posAssign + 1))) {
            // failed to parse expression that might be assigned
            m_exprFailInfo += "Bad Syntax of operation or bad count of given operands or bad type of operands were given\n"s;
            return false;
        }
        return true;

    }

    if (ParseRightSide(line)) {
        return true;
    }
    // failed parse expression that might be calculated and viewed
    m_exprFailInfo += "Unknown Command, Bad Syntax of operation or bad count of given operands or bad type of operands were given\n"s;
    return false;
}

bool CExpression::ParseLeftSide(const std::string &leftSide) {
    istringstream iss(leftSide);
    iss >> m_leftSideVarName;
    return EndCheck(iss);
}

bool CExpression::ParseRightSide(const std::string &rightSide) {
    if (ParseOperation(rightSide) && ParseOperands(rightSide))
        return true;
    else if (m_assign && CheckAssignOperation(istringstream(rightSide)))
        return true;
    return false;
}

string CExpression::RemoveSpaces(std::string line) const {
    string tmp(move(line));
    tmp.pop_back();
    return tmp;
}


bool CExpression::ParseCoordinates(std::istringstream &iss, size_t &fCoord, size_t &sCoord) {
    char lpar, rpar, sep;
    iss >> lpar >> fCoord >> sep >> sCoord >> rpar;
    return lpar == '[' && rpar == ']' && sep == ',' && iss.good();
}


bool CExpression::ParseDimensions(istringstream &iss, size_t &row, size_t &col) {
    char lPar, rPar, sep;
    iss >> lPar >> row >> sep >> col >> rPar;
    return lPar == '(' && rPar == ')' && sep == ',' && iss.good();
}

bool CExpression::EndCheck(std::istringstream &iss) {
    char c;
    iss >> c;
    return iss.eof();
}

bool CExpression::ParseOperation(const std::string &line) {
    if (IsOperation(line, EOperation::MULTIMAT))
        return true;
    else if (IsOperation(line, EOperation::MULTIALPHA))
        return true;
    else if (IsOperation(line, EOperation::ADD))
        return true;
    else if (IsOperation(line, EOperation::SUB))
        return true;
    else if (IsOperation(line, EOperation::MERGE))
        return true;
    else if (IsOperation(line, EOperation::SPLIT))
        return true;
    else if (IsOperation(line, EOperation::TRANS))
        return true;
    else if (IsOperation(line, EOperation::INVER))
        return true;
    else if (IsOperation(line, EOperation::DETERMINANT))
        return true;
    else if (IsOperation(line, EOperation::RANK))
        return true;
    else if (IsOperation(line, EOperation::GEM))
        return true;
    else if (m_assign) {
        m_operation = EOperation::ASSIGN;
        return true;
    }
    return false;

}

bool CExpression::IsOperation(const std::string &line, EOperation eOperation) {
    size_t pos = line.find((c_operations.at(eOperation)));
    if (pos == string::npos)
        return false;
    m_operation = eOperation;
    return true;
}

bool CExpression::CheckBinaryOperation(std::istringstream &iss) {
    string firstOperand, secondOperand, operation;
    iss >> firstOperand >> operation >> secondOperand;
    if (operation != RemoveSpaces(c_operations.at(m_operation)))
        return false;
    m_operandsString.emplace_back(firstOperand);
    m_operandsString.emplace_back(secondOperand);
    return EndCheck(iss);
}

bool CExpression::CheckUnaryOperation(std::istringstream &iss) {
    string firstOperand, operation;
    iss >> operation >> firstOperand;
    if (operation != RemoveSpaces(c_operations.at(m_operation)))
        return false;
    m_operandsString.emplace_back(firstOperand);
    return EndCheck(iss);
}

bool CExpression::CheckMergeOperation(std::istringstream &iss) {
    string firstOperand, secondOperand, operation;
    iss >> operation >> firstOperand >> secondOperand;
    if (operation != RemoveSpaces(c_operations.at(m_operation)))
        return false;
    m_operandsString.emplace_back(firstOperand);
    m_operandsString.emplace_back(secondOperand);
    return EndCheck(iss);
}

bool CExpression::CheckAlphaMultiOperation(istringstream &iss) {
    string firstOperand, secondOperand, operation;
    iss >> firstOperand >> operation >> secondOperand;
    if (operation != RemoveSpaces(c_operations.at(m_operation)))
        return false;

    if (ParseAlpha(firstOperand)) {
        m_operandsString.emplace_back(secondOperand);
    } else if (ParseAlpha(secondOperand)) {
        m_operandsString.emplace_back(firstOperand);
    } else
        return false;
    return true;
}


bool CExpression::CheckSplitOperation(std::istringstream &iss) {
    string firstOperand, operation;
    iss >> operation >> firstOperand;
    if (operation != RemoveSpaces(c_operations.at(m_operation)) || !ParseDimensions(iss, m_rRow, m_rColumn)
        || !ParseCoordinates(iss, m_rFirstCoord, m_rSecondCoord))
        return false;
    m_operandsString.emplace_back(firstOperand);
    return EndCheck(iss);
}


bool CExpression::CheckAssignOperation(std::istringstream &&iss) {
    string firstOperand;
    iss >> firstOperand;
    m_operandsString.emplace_back(move(firstOperand));
    return EndCheck(iss);
}

bool CExpression::ParseOperands(const string & line) {
    std::istringstream iss (line);
    if (m_operation == EOperation::ADD || m_operation == EOperation::MULTIMAT
        || m_operation == EOperation::SUB)
        return CheckBinaryOperation(iss);
    else if (m_operation == EOperation::MULTIALPHA)
        return CheckAlphaMultiOperation(iss);
    else if (m_operation == EOperation::TRANS || m_operation == EOperation::INVER
             || m_operation == EOperation::DETERMINANT || m_operation == EOperation::RANK
             || m_operation == EOperation::GEM)
        return CheckUnaryOperation(iss);
    else if (m_operation == EOperation::MERGE)
        return CheckMergeOperation(iss);
    else if (m_operation == EOperation::SPLIT)
        return CheckSplitOperation(iss);
    else
        return false;
}

bool CExpression::ReadRow(istringstream &iss, vector<vector<double>> &tmpMat, size_t &nNotNull) {
    char firstPar = '\0', separator = ',';
    double currentNumber;
    vector<double> currentRow;

    iss >> firstPar;
    if (firstPar != '(')
        return false;
    while (iss.good() && separator == ',') {
        iss >> currentNumber >> separator;
        if (currentNumber != 0)
            nNotNull++;
        currentRow.emplace_back(currentNumber);
    }
    tmpMat.emplace_back(currentRow);

    if (separator != ')' || !iss.good() || currentRow.empty() || currentRow.size() != tmpMat[0].size())
        return false;
    return true;
}

bool CExpression::ParseMatrix(const string &line, vector<vector<double>> &numbers,
                              size_t &nNonNull) {
    istringstream iss(line);
    char firstPar, separator = ',';
    iss >> firstPar;
    if (firstPar != '(')
        return false;
    while (iss.good() && ReadRow(iss, numbers, nNonNull) && separator == ',')
        iss >> separator;
    return separator == ')' && EndCheck(iss);
}

void CExpression::Assign() {
    m_resultMat = m_operands[0];
}

bool CExpression::ParseAlpha(const string &line) {
    std::istringstream iss (line);
    iss >> m_multiplicationAlpha;
    if (iss.fail())
        return false;
    return EndCheck(iss);
}
