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
    CLoader m_loader;
    std::vector<std::shared_ptr<CMatrix>> m_log;
    std::map<std::string, std::shared_ptr<CMatrix>> m_variables;

    bool OperandsStringsParsedToMatrices(CExpression&);
    bool CreateMat(CExpression&, const std::string&, std::shared_ptr<CMatrix>&);


public:
    CHandler() = default;

    bool Handle();                         // controls the run of an application

    void Print (ECommand, bool);              // message to user
    void Print (std::shared_ptr<CMatrix>);    // print of result

    bool Load ();                       // loading last state of the calculator from the file
    bool Save ();                       // saving last state of the calculator in the file
                                        // (in file will be saved data from m_variables )
    void Info();                        // show info for every command
    void View();                        // show value of all of Variables or show only selected one
};


