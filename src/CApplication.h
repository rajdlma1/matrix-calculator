/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once
#include "CHandler.h"

/**
 * Starts the run of application
*/
class CApplication {
private:
    CHandler m_handler;


public:
    CApplication();
/**
* Run the application.
*
* @return Number value.
*/
    int Run();

};
