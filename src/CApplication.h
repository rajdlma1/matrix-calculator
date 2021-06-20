/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include "CHandler.h"

class CApplication {
private:
    CHandler m_handler;


public:
    CApplication ();

    int Run();

};
