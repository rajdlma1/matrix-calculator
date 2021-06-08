/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CMatrix.h"
#include <string>
#include <vector>
#include <memory>
#include "EOperation.h"

#pragma once

class CExpression {
    size_t m_leftSideColumn;
    size_t m_leftSideRow;
    size_t m_posOperationSymbol;
    std::string m_leftSideVarName;
    bool ParseLeftSide (const std::string & );
    bool ParseCoordinates(std::istringstream &);
    bool ParseRightSide (const std::string & );
    bool ParseOperation (const std::string &);
    bool ParseOperands (std::istringstream &&);
    bool IsOperation (const std::string &, const std::string&, EOperation);
    void RemoveSpaces (std::string &);
    bool EndCheck (std::istringstream &);

public:
    double m_multiplicationAlpha;                       // in Case of multiplication read in ParseExpression
    double m_resultNumber;                              // result field for operations with double as return value
    std::vector<std::shared_ptr<CMatrix>> m_operands;   // operands needed for operation is read in this vector
    std::shared_ptr<CMatrix> m_resultMat;               // result field for operations with
                                                        // shared_ptr<CMatrix> as return value

    EOperation m_operation;                             // current Operation
    bool m_newVar;                                      // symptom of newVariable was created

    CExpression();

    bool ParseExpression ( std::string & line); // checks if the expression is an assigment of a new variable
                                                // or reassigment of an old one
                                                // or any of the Matrix operation
                                                // nice to have:
                                                // also will save this expression into history no matter about countable possibility
    bool Solve ();

    std::shared_ptr<CMatrix> GetResultMat (){
        return m_resultMat;
    }
};
