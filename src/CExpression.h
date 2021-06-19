/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CMatrix.h"
#include "CCalculator.h"
#include "EOperation.h"

#include <string>
#include <sstream>
#include <vector>
#include <tuple>
#include <memory>
#include <map>


#pragma once

class CExpression {
    size_t m_lColumn;
    size_t m_lRow;
    size_t m_rColumn;
    size_t m_rRow;
    size_t m_rFirstCoord;
    size_t m_rSecondCoord;
    bool CheckBinaryOperation (std::istringstream&);
    bool CheckUnaryOperation (std::istringstream&);
    bool CheckMergeOperation (std::istringstream&);
    bool CheckSplitOperation (std::istringstream&);
    bool CheckAssignOperation (std::istringstream&&);

    bool ParseLeftSide (const std::string & );
    bool ParseRightSide (const std::string & );

    bool ParseDimensions(std::istringstream &, size_t& , size_t&);
    bool ParseCoordinates (std::istringstream&, size_t&, size_t&);

    bool ParseOperation (const std::string &);
    bool IsOperation (const std::string &, EOperation);

    bool ParseOperands (std::istringstream &&);
    std::string RemoveSpaces (std::string )const ;
    bool ReadRow (std::istringstream&, std::vector<std::vector<double>> &, size_t&);

    bool EndCheck (std::istringstream &);

    void Assign();

    static const  std::map<EOperation,std::string> c_operations;

public:

    double m_multiplicationAlpha;                       // in Case of multiplication read in ParseExpression
    double m_resultNumber;                              // result field for operations with double as return value
    std::vector<std::shared_ptr<CMatrix>> m_operands;   // operands needed for operation is read in this vector
    std::vector<std::string> m_operandsString;
    std::shared_ptr<CMatrix> m_resultMat;               // result field for operations with
                                                        // shared_ptr<CMatrix> as return value

    EOperation m_operation;                             // current Operation
    bool m_assign;                                      // symptom of newVariable was created
    std::string m_leftSideVarName;

    CExpression(): m_lColumn(0), m_lRow(0), m_rColumn(0),m_rRow(0),m_rSecondCoord(0), m_rFirstCoord(0), m_resultNumber(0), m_resultMat(
            nullptr),m_assign(false), m_multiplicationAlpha(0), m_operation(EOperation::UNKNOWN){}

    bool ParseExpression ( std::string & line); // checks if the expression is an assigment of a new variable
                                                // or reassigment of an old one
                                                // or any of the Matrix operation
                                                // nice to have:
                                                // also will save this expression into history no matter about countable possibility
    bool Solve ();

    bool ParseMatrix (const std::string &, std::vector<std::vector<double>>&, size_t&);

    std::shared_ptr<CMatrix> GetResultMat (){
        return m_resultMat;
    }

    bool CheckAlphaMultiOperation(std::istringstream &);

    bool ParseAlpha(std::istringstream &&);
};
