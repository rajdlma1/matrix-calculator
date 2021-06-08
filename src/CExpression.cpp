/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include <sstream>
#include "CExpression.h"
#include "CCalculator.h"

using namespace std;

bool CExpression::Solve() {
    switch (m_operation) {
        case EOperation::MULTIALPHA:
            m_resultMat = m_operands[0]->Mul(m_multiplicationAlpha);
            return true; // case solved return true;
        case EOperation::TRANS:
            m_resultMat = m_operands[0]->Tra();
            return true;

        case EOperation::RANK:
            m_resultNumber = m_operands[0]->Rank();
            return true;

        case EOperation::GEM:
            m_resultMat = m_operands[0]->Gem();
            return true;
        /*
        TODO------------
         OTHER POLYMORHIC CALLS USAGE
        TODO------------
        */

        // other operations like addition, subtraction, merging, matrixMultiplication
        // will use static class of CCalculator and it's methods.
        case EOperation::ADD:
            m_resultMat = CCalculator::Add(m_operands[0], m_operands[1]);
            return true;
        /*
        TODO------------
          OTHER CCALCULATOR METHODS USAGE
        TODO------------
        */
        default:
            return false; // insoluble case return false;
    }

}

bool CExpression::ParseExpression(std::string & line) {

    size_t posAssign = line.find('=');
    if (posAssign != string::npos)
    {
        if (!ParseLeftSide (line.substr(0, posAssign)))
        {
            // problem with parsing coordinates
            // or no Variable name on the LeftSide of Assignment
            return false;
        }
        if (!ParseRightSide(line.substr(posAssign + 1)))
        {
            // failed to parse expression that might be assigned
            return false;
        }
        return true;

    }

    if (ParseRightSide(line)){
        // failed parse expression that might be calculated and viewed
    }

    return false;
}

bool CExpression::ParseLeftSide(const std::string &leftSide) {

    size_t posOfFirstSquarePar = leftSide.find_first_of('[');

    istringstream iss (leftSide);
    iss >> m_leftSideVarName;
    if (posOfFirstSquarePar != string::npos){
        ParseCoordinates(iss);
    }
    return EndCheck(iss);
}

void CExpression::RemoveSpaces(std::string &line) {
    for (auto it = line.begin(); it != line.end(); it++){
        if (*it == '\t' || *it ==' '){
            line.erase(it);
            it--;
        }
    }

}

bool CExpression::ParseCoordinates( istringstream &iss) {
    char lpar1,lpar2,rpar1,rpar2;
    iss >> lpar1 >> m_leftSideRow >> rpar1 >> lpar2 >> m_leftSideColumn >> rpar2;
    return lpar1 == lpar2 && lpar1 == '[' && rpar1 == rpar2 && rpar1 == ']';
}

bool CExpression::ParseRightSide(const std::string & rightSide) {
    bool isOper = false, isMatrix = false, isRightOperand = false;

    if (ParseOperation(rightSide) && ParseOperands(istringstream(rightSide)))
        return true;
    else
        return ParseMatrix(rightSide);
/*
    if ((isOper = ParseOperation(rightSide)))
        isRightOperand = ParseOperands(rightSide);
    if (isRightOperand && isOper)
        return true;*/



    return false;
}
bool CExpression::EndCheck( std::istringstream & iss) {
char c;
iss >> c;
return iss.eof();
}

bool CExpression::ParseOperation(const std::string &line ) {
    if (IsOperation (line, " x ", EOperation::MULTIMAT))
        return true;
    else if (IsOperation (line, " * ", EOperation::MULTIALPHA))
        return true;
    else if (IsOperation (line, " + ", EOperation::ADD))
        return true;
    else if (IsOperation (line, " - ", EOperation::SUB))
        return true;
    else if (IsOperation(line, " mer ", EOperation::MERGE))
        return true;
    else if (IsOperation(line, " spl ", EOperation::SPLIT))
        return true;
    else if (IsOperation(line, " inv ", EOperation::INVER))
        return true;
    else if (IsOperation(line, " det ", EOperation::DETERMINANT))
        return true;
    else if (IsOperation(line, " ran ", EOperation::RANK))
        return true;
    else if (IsOperation(line, " gem ", EOperation::GEM))
        return true;
    return false;

}

bool CExpression::IsOperation(const std::string & line,const string& operationSymbol,
                                EOperation eOperation) {
    size_t pos = line.find(operationSymbol);
    if (pos == string::npos)
        return false;
    m_operation = eOperation;
    m_posOperationSymbol = pos;
    return true;
}

bool CExpression::ParseOperands(std::istringstream && iss) {
    switch (m_operation)
        case EOperation:::
    return EndCheck(iss);
}

