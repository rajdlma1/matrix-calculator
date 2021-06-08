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
    // in case of using space in name of Variable,
    // space will not be used it will be skipped
    RemoveSpaces(line);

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
    if (posOfFirstSquarePar == string::npos){
        m_leftSideVarName = leftSide;
    }
    else {
        m_leftSideVarName = leftSide.substr(0,posOfFirstSquarePar - 1);
    }
    return ParseCoordinates(leftSide.substr(posOfFirstSquarePar)) && !m_leftSideVarName.empty();
}

void CExpression::RemoveSpaces(std::string &line) {
    for (auto it = line.begin(); it != line.end(); it++){
        if (*it == '\t' || *it ==' '){
            line.erase(it);
            it--;
        }
    }

}

bool CExpression::ParseCoordinates(const std::string &line) {
    istringstream iss (line);
    char lpar1,lpar2,rpar1,rpar2;
    iss >> lpar1 >> m_leftSideRow >> rpar1 >> lpar2 >> m_leftSideColumn >> rpar2;
    return lpar1 == lpar2 && lpar1 == '[' && rpar1 == rpar2 && rpar1 == ']' && EndCheck(iss);
}

bool CExpression::ParseRightSide(const std::string & line) {
    return false;
}
bool CExpression::EndCheck( std::istringstream & iss) {
char c;
iss >> c;
return iss.eof();
}
