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

bool CExpression::ParseExpression(const std::string & line) {
    size_t posAssign = line.find('=');
    if (posAssign == string::npos)
    {
        if (!ParseLeftSide (line.substr(0, posAssign)))
        {

        }
        if (!ParseRightSide(line.substr(posAssign + 1, line.size())))
        {

        }


    } else {
        if (!ParseRightSide(line)){

        }
    }

    return false;
}
