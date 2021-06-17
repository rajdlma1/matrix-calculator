/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include "CMatrix.h"
#include <vector>

class CDenseMat: public CMatrix {
private:
    std::vector<std::vector<double>> m_matrix; // Matrix represented as 2D ARAY
public:
    CDenseMat(std::vector<double>& numbers,  size_t& rows, size_t& cols);

    ~CDenseMat() override = default;

    /*virtual std::shared_ptr<CMatrix> Tra() override;

    virtual std::shared_ptr<CMatrix> Cut() override;

    virtual std::shared_ptr<CMatrix> Inv() override;

    virtual std::size_t Rank() override;

    virtual std::shared_ptr<CMatrix> Mul (double)override;

    virtual std::shared_ptr<CMatrix> Gem() override;

    virtual std::ostream &Print(std::ostream &) const override;*/

};
