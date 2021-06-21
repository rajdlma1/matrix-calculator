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
///
///
///
class CHandler {
private:

    static const std::string c_info;
    static const std::string c_saveFile;
    CLoader m_loader;
    std::map<std::string, std::shared_ptr<CMatrix>> m_variables;

    bool OperandsStringsParsedToMatrices(CExpression&);
    bool CreateMat(CExpression&, const std::string&, std::shared_ptr<CMatrix>&);
    bool ParseMat (std::istringstream&, const std::string&, std::vector<std::vector<double>>&, std::shared_ptr<CMatrix>& );
    bool ParseDMat(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat,std::shared_ptr<CMatrix>&);
    bool ReadRow(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat);

public:
    CHandler() = default;

    bool Handle();                         // controls the run of an application
    void Load ();                       // loading last state of the calculator from the file
    void Save ();                       // saving last state of the calculator in the file
                                        // (in file will be saved data from m_variables )
    void Info()const;                        // show info for every command
    void View();                        // show value of all of Variables or show only selected one
    bool EndCheck(std::istringstream &);

    bool ParseSMat(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat,std::shared_ptr<CMatrix>&);

    bool ReadElement(std::istringstream &iss, std::vector<std::vector<double>> &tmpMat);

    void PrepareTmpMat(size_t rowDim, size_t colDim, std::vector<std::vector<double>> &tmpMat);

    void AddToTmpVariables(std::map<std::string,std::shared_ptr<CMatrix>> &tmpVariables, std::string &varName,
                           std::shared_ptr<CMatrix>& resMat);

    void MergeVariables(std::map<std::string, std::shared_ptr<CMatrix>>& loadedVarialbes);
    void ViewVar(const std::pair<const std::string, std::shared_ptr<CMatrix>> &mapPair) const;
};


