/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CApplication.h"

CApplication::CApplication() = default;
int CApplication::Run() {

    while( true )
    {
        if(!m_handler.Handle())
            break;
    }
    return 0;
}

