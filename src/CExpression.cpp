/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/


#include "CExpression.h"


using namespace std;

const map<EOperation, string> c_operations = {{EOperation::ADD, " + "}, {EOperation::SUB, " - "}, {EOperation::MULTIMAT, " x "}
                                            ,{EOperation::MULTIALPHA, " * "}, {EOperation::TRANS, " tra "}, {EOperation::INVER, " inv "}
                                            ,{EOperation::DETERMINANT, " det "}, {EOperation::RANK, " ran "}, {EOperation::GEM, " gem "}
                                            ,{EOperation::MERGE, " mer "}, {EOperation::SPLIT, " spl "}};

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
        ParseDimensions(iss);
    }
    return EndCheck(iss);
}

string CExpression::RemoveSpaces(std::string line)const {
    string tmp (move(line));
    tmp.erase(0);
    tmp.pop_back();
    return tmp;
}


bool CExpression::ParseCoordinates(std::istringstream &iss) {
    char lpar,rpar, sep;
    iss >> lpar >> m_rFirstCoord >> sep >> m_rSecondCoord >> rpar;
    return lpar == '(' && rpar == ')' && sep == ',' && iss.good();
}



bool CExpression::ParseDimensions(istringstream &iss) {
    char lpar1,lpar2,rpar1,rpar2;
    iss >> lpar1 >> m_lRow >> rpar1 >> lpar2 >> m_lColumn >> rpar2;
    return lpar1 == lpar2 && lpar1 == '[' && rpar1 == rpar2 && rpar1 == ']' && iss.good();
}

bool CExpression::ParseRightSide(const std::string & rightSide) {
    if (ParseOperation(rightSide) && ParseOperands(istringstream(rightSide)))
        return true;
    else
        return ParseOperand(rightSide);
}
bool CExpression::EndCheck( std::istringstream & iss) {
char c;
iss >> c;
return iss.eof();
}

bool CExpression::ParseOperation(const std::string &line ) {
    if (IsOperation (line, EOperation::MULTIMAT))
        return true;
    else if (IsOperation (line,  EOperation::MULTIALPHA))
        return true;
    else if (IsOperation (line, EOperation::ADD))
        return true;
    else if (IsOperation (line,  EOperation::SUB))
        return true;
    else if (IsOperation(line,  EOperation::MERGE))
        return true;
    else if (IsOperation(line, EOperation::SPLIT))
        return true;
    else if (IsOperation(line,EOperation::TRANS))
        return true;
    else if (IsOperation(line,  EOperation::INVER))
        return true;
    else if (IsOperation(line,  EOperation::DETERMINANT))
        return true;
    else if (IsOperation(line,  EOperation::RANK))
        return true;
    else if (IsOperation(line,  EOperation::GEM))
        return true;
    return false;

}

bool CExpression::IsOperation(const std::string & line, EOperation eOperation) {
    size_t pos = line.find(c_operations[eOperation]);
    if (pos == string::npos)
        return false;
    m_operation = eOperation;
    return true;
}

bool CExpression::ParseBinaryOperation(std::istringstream &iss) {
    string firstOperand, secondOperand, operation;
    iss >> firstOperand >> operation >> secondOperand;
    if (operation != RemoveSpaces(c_operations[m_operation])
        || !ParseOperand(firstOperand) || !ParseOperand (secondOperand) )
        return false;
    return EndCheck(iss);
}

bool CExpression::ParseUnaryOperation(std::istringstream &iss) {
    string firstOperand, operation;
    iss >>  operation >> firstOperand ;
    if (operation != RemoveSpaces(c_operations[m_operation]) || !ParseOperand(firstOperand))
        return false;
    return EndCheck(iss);
}

bool CExpression::ParseMergeOperation(std::istringstream & iss) {
    string firstOperand, secondOperand, operation;
    iss >>  operation >> firstOperand >> secondOperand;
    if (operation != RemoveSpaces(c_operations[EOperation::MERGE]) || !ParseOperand(firstOperand)
        || !ParseOperand(secondOperand))
        return false;
    return EndCheck(iss);
}

bool CExpression::ParseSplitOperation(std::istringstream & iss) {
    string firstOperand, operation;
    iss >>  operation >> firstOperand;
    if (operation != RemoveSpaces(c_operations[EOperation::SPLIT]) || !ParseDimensions(iss)
        || !ParseCoordinates(iss))
        return false;
    return EndCheck(iss);
}



bool CExpression::ParseOperands(std::istringstream && iss) {

    if (    m_operation == EOperation::ADD || m_operation == EOperation::MULTIMAT
        ||  m_operation == EOperation::SUB || m_operation == EOperation::MULTIALPHA )
        return ParseBinaryOperation (iss);
    else if (m_operation == EOperation::TRANS || m_operation == EOperation::INVER
             ||  m_operation == EOperation::DETERMINANT || m_operation == EOperation::RANK
             ||  m_operation == EOperation::GEM )
        return ParseUnaryOperation(iss);
    else if (m_operation == EOperation::MERGE)
        return ParseMergeOperation(iss);
    else if (m_operation == EOperation::SPLIT)
        return ParseSplitOperation(iss);
    else
        return false;
}


