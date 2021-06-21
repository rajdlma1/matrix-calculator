/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include <map>
#include <vector>
#include <memory>
#include <fstream>
#include <string>
#include <iostream>
#include "CLoader.h"
#include "ECommand.h"
#include "CExpression.h"
#include "CMatrix.h"
#include "CDenseMat.h"
#include "CSparseMat.h"

/**
 * This class controls run of the application.
 */
class CHandler {
private:
    /**
    * String of information, how to use the application.
    */
    static const std::string c_info;

    /**
    * Name of saveFile.
    */
    static const std::string c_saveFile;

    /**
    * Loader and parser of Commands.
    */
    CLoader m_loader;

    /**
    * Data about assigned variables of current run.
    */
    std::map<std::string, std::shared_ptr<CMatrix>> m_variables;

    /**
    * Check if all given operands are correct and try to create interpretation appropriate for calculations.
    *
    * @param[in] expr Parsed expression where are stored operands.
    *
    * @return Success return True, any type of fail False.
    */
    bool OperandsStringsParsedToMatrices(CExpression &expr);

    /**
    * Check if given string is in correct syntax and correct matrix rules and if so then create final matrix object.
    *
    * @param[in] expr Parsed expression where are stored operands.
     *
     * @param[in] strMat String containing possible matrix record
     *
     * @param[out] resMat pointer to created Matrix
    *
    * @return Success return True, any type of fail False.
    */
    bool CreateMat(CExpression &expr, const std::string & strMat, std::shared_ptr<CMatrix> &resMat);

    /**
    * Try to parse matrix's saving syntax while loading and create Matrix object
    *
    * @param[in] iss iStringStream used for reading from it
    *
    * @param[in] matType Type of loaded matrix.
    *
    * @param[out] resMat Pointer to created Matrix
    *
    * @return Success return True, any type of fail False.
    */
    bool ParseMat(std::istringstream &iss, const std::string & matType, std::shared_ptr<CMatrix> &resMat);

    /**
    * Try to Parse dense matrix's saving syntax while loading and create Matrix object
    *
    * @param[in] iss iStringStream used for reading from it
    *
    * @param[out] resMat Pointer to created Matrix
    *
    * @return Success return True, any type of fail False.
    */
    bool ParseDMat(std::istringstream &iss, std::shared_ptr<CMatrix> &resMat);

/**
    * Try to load one row from iss to tmpMat
    *
    * @param[in] iss iStringStream used for reading from it
    *
    * @param[out] tmpMat 2D array of loaded matrix
    *
    * @return Success return True, any type of fail False.
    */
    bool ReadRow(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat);

    /**
    * Try to Parse sparse matrix's saving syntax while loading and create Matrix object
    *
    * @param[in] iss iStringStream used for reading from it
    *
    * @param[out] resMat Pointer to created Matrix
    *
    * @return Success return True, any type of fail False.
    */
    bool ParseSMat(std::istringstream &iss, std::shared_ptr<CMatrix> &);

    /**
    * Will view current variable.
    *
    * @param[in] mapPair Current Variable to be viewed.
    *
    */
    void ViewVar(const std::pair<const std::string,std::shared_ptr<CMatrix>> &mapPair) const;

    /**
     * Read name of variable after command VIEW.
     *
     * @param[in] iss IStringStream.
     *
     * @return Checks rightness of command pattern.
     */
    bool EndCheck(std::istringstream &);

    /**
     * TmpMat will be resized to required dimensions.
     *
     * @param[in] rowDim Number of rows.
     *
     * @param[in] colDim Number of columns.
     *
     * @param[out] tmpMat 2D array of loaded matrix.
     */
    void PrepareTmpMat(const size_t& rowDim, const size_t& colDim, std::vector<std::vector<double>> &tmpMat);

    /**
     * Will merge loaded variables from file with variables assigned in this run of application
     *
     * @param[in] loadedVarialbes Loaded variables from file.
     */
    void MergeVariables(std::map<std::string, std::shared_ptr<CMatrix>> &loadedVarialbes);

    /**
     * Will Add loaded variable from file to temporary storage.
     *
     * @param[in] tmpVariables Loaded variables from file in temporary storage.
     *
     * @param[in] varName Name of currently added variable.
     *
     * @param[in] resMat Matrix of currently added variable.
     */
    void AddToTmpVariables(std::map<std::string, std::shared_ptr<CMatrix>> &tmpVariables, std::string &varName,
                           std::shared_ptr<CMatrix> &resMat);

    /**
    * Try to load one element from iss to tmpMat
    *
    * @param[in] iss iStringStream used for reading from it
    *
    * @param[out] tmpMat 2D array of loaded matrix
    *
    * @return Success return True, any type of fail False.
    */
    bool ReadElement(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat);

public:

    CHandler() = default;

/**
 * Control run of and application, reacts to users commands.
 */
    bool Handle();                         // controls the run of an application
/**
 * Loads data from saveFile which is possible to use after load.
 */
    void Load();                       // loading last state of the calculator from the file
/**
 * Saves data to saveFile where data will remain after termination of the application.
 */
    void Save();                       // saving last state of the calculator in the file
/**
* Prints info table for User.
*/
    void Info() const;                        // show info for every command
/**
* View all variables or only one which User defined.
*/
    void View();                        // show value of all of Variables or show only selected one
};


