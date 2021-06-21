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

/**
 * Parse expression, checks expression rightness, evaluate the expression.
 */
class CExpression {

    /**
     * Checks binary operation syntax rightness
     *
     * @param[in] iss iStringStream used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool CheckBinaryOperation(std::istringstream &iss);

    /**
     * Checks unary operation syntax rightness
     *
     * @param[in] iss iStringStream used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool CheckUnaryOperation(std::istringstream &iss);

    /**
     * Checks merge operation syntax rightness
     *
     * @param[in] iss iStringStream used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool CheckMergeOperation(std::istringstream &iss);

    /**
     * Checks split operation syntax rightness
     *
     * @param[in] iss iStringStream used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool CheckSplitOperation(std::istringstream &iss);

    /**
     * Checks assign operation syntax rightness
     *
     * @param[in] iss iStringStream used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool CheckAssignOperation(std::istringstream &&iss);

/**
     * Checks alpha multiplication operation syntax rightness
     *
     * @param[in] iss iStringStream used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool CheckAlphaMultiOperation(std::istringstream &iss);

    /**
     * Parse left side of expression syntax
     *
     * @param[in] line string used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseLeftSide(const std::string &line);

    /**
     * Parse right side of expression syntax
     *
     * @param[in] line string used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseRightSide(const std::string &line);

    /**
     * Parse operands for specific operation
     *
     * @param[in] line string used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseOperands(const std::string &line);

    /**
     * Parse number alpha from line
     *
     * @param[in] line string used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseAlpha(const std::string &line);

    /**
     * Parse dimensions from line
     *
     * @param[in] line string used for reading from it
     *
     * @param[out] iRows Row Dimension
     *
     * @param[out] iCols Columns Dimension
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseDimensions(std::istringstream &iss, size_t &iRows, size_t &iCols);

    /**
     * Parse coordinates from line
     *
     * @param[in] line string used for reading from it
     *
     * @param[out] lCoord Left coordinate integer
     *
     * @param[out] rCoord Right coordinate integer
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseCoordinates(std::istringstream &iss, size_t &lCoord, size_t &rCoord);

    /**
     * Parse operation from line
     *
     * @param[in] line string used for reading from it
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseOperation(const std::string &line);

    /**
     * Check opration from line
     *
     * @param[in] line string used for reading from it
     *
     * @param[in] oper Operation Type
     *
     * @return Success return True, any type of fail False.
    */
    bool IsOperation(const std::string &line, EOperation oper);

    /**
     * removes spaces from string.
     *
     * @param[in] line Operation Type.
     *
     * @return String whitout spaces.
    */
    std::string RemoveSpaces(std::string line) const;

    /**
     * Reads one row from iss to tmpMat.
     *
     * @param[in,out] iss iStringStream used for reading from it.
     *
     * @param[in,out]  tmpMat 2D currently loaded matrix.
     *
     * @param[out]  nNotNull count of not null elements in row.
     *
     * @return Success return True, any type of fail False.
    */
    bool ReadRow(std::istringstream & iss, std::vector<std::vector<double>> &tmpMat, size_t &nNotNull);

    /**
    * Check if iStringStream is in the end.
    *
    * @param iss Checked iStringStream.
    *
    * @return True if iss is in the end otherwise false.
    */
    bool EndCheck(std::istringstream &);

    /**
    * Assign the only operand as result matrix.
    */
    void Assign();

    /**
    * Map of operations and their key phrases.
    */
    static const std::map<EOperation, std::string> c_operations;

public:
    /**
    * Count of columns
    */
    size_t m_rColumn;

    /**
    * Count of rows
    */
    size_t m_rRow;

    /**
    * Value of first coord
    */
    size_t m_rFirstCoord;

    /**
    * Value of second coord
    */
    size_t m_rSecondCoord;

    /**
    * String made of phrases when fail happen, to inform user whats happen
    */
    std::string m_exprFailInfo;

    /**
    * Number that multiplies the matrix
    */
    double m_multiplicationAlpha;                       // in Case of multiplication read in ParseExpression

    /**
    * Number is result of solving expression
    */
    double m_resultNumber;                              // result field for operations with double as return value

    /**
    * Appropriate Operands to calculate with.
    */
    std::vector<std::shared_ptr<CMatrix>> m_operands;   // operands needed for operation is read in this vector

    /**
    * Operands in string form, not yet processed.
    */
    std::vector<std::string> m_operandsString;

    /**
    * Result Matrix.
    */
    std::shared_ptr<CMatrix> m_resultMat;               // result field for operations with

    /**
    * Type of operation entered.
    */
    EOperation m_operation;                             // current Operation

    /**
    * Line from user contains '='.
    */
    bool m_assign;                                      // symptom of assignment

    /**
    * Variable name to which it will be assigned.
    */
    std::string m_leftSideVarName;

    CExpression() : m_rColumn(0), m_rRow(0), m_rFirstCoord(0), m_rSecondCoord(0), m_multiplicationAlpha(0),
                    m_resultNumber(0), m_resultMat(
                    nullptr), m_operation(EOperation::UNKNOWN), m_assign(false) {}
    /**
    * Parsing line entered from user like expression to solve.
     *
     * @param line Line that does not contain command, now parsed as expression.
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseExpression(std::string &line);

    /**
     * Call methods of CCalculation and trying to get defined mathematical result.
     *
     * @param line Line that does not contain command, now parsed as expression.
     *
     * @return Evaluation was without problem, result is defined TRUE, else mathematical error False.
    */
    bool Solve();

    /**
     * Check correct syntax of matrix in iss if so set the tmpMat matrix
     *
     * @param[in,out] iss iStringStream used for reading from it.
     *
     * @param[in,out]  tmpMat 2D currently loaded matrix.
     *
     * @param[out]  nNotNull count of not null elements in row.
     *
     * @return Success return True, any type of fail False.
    */
    bool ParseMatrix(const std::string &, std::vector<std::vector<double>> &, size_t &);


};
