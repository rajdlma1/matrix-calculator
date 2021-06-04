/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include "CMatrix.h"

class CCalculator {
public:
    static std::shared_ptr<CMatrix> Merge (const std::shared_ptr<CMatrix>, std::shared_ptr<CMatrix>);

    static std::shared_ptr<CMatrix> Mul (const std::shared_ptr<CMatrix>, std::shared_ptr<CMatrix>);

    static std::shared_ptr<CMatrix> Add (const std::shared_ptr<CMatrix>, std::shared_ptr<CMatrix>);

    static std::shared_ptr<CMatrix> Sub (const std::shared_ptr<CMatrix>, std::shared_ptr<CMatrix>);
};