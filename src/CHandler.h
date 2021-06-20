/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include <map>
#include <vector>
#include <memory>
#include <string>
#include "CLoader.h"
#include "CMatrix.h"
#include "ECommand.h"
#include "CExpression.h"


class CHandler {
private:

    static const std::string c_info;
    static const std::string c_saveFile;
    CLoader m_loader;
    std::vector<std::string> m_log;
    std::map<std::string, std::shared_ptr<CMatrix>> m_variables;

    bool OperandsStringsParsedToMatrices(CExpression&);
    bool CreateMat(CExpression&, const std::string&, std::shared_ptr<CMatrix>&);
    bool ParseMat (std::istringstream&, const std::string&, std::vector<std::vector<double>>& );

public:
    CHandler() = default;

    bool Handle();                         // controls the run of an application

    /*void Print (ECommand, bool);              // message to user
    void Print (std::shared_ptr<CMatrix>);    // print of result*/

    void Load ();                       // loading last state of the calculator from the file
    void Save ();                       // saving last state of the calculator in the file
                                        // (in file will be saved data from m_variables )
    void Info()const;                        // show info for every command
    void View()const;                        // show value of all of Variables or show only selected one
};


