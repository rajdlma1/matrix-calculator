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
     explicit CDenseMat(const std::vector<std::vector<double>> &numbers);

    ~CDenseMat() override = default;

    double getIRowJColValue(const size_t&, const size_t&)const override ;
    std::vector<double> getIRow(const size_t&)const override;
    std::vector<double> getICol(const size_t&)const override;

    /*virtual std::shared_ptr<CMatrix> Tra() override;

    virtual std::shared_ptr<CMatrix> Cut() override;

    virtual std::shared_ptr<CMatrix> Inv() override;

    virtual std::size_t Rank() override;

    virtual std::shared_ptr<CMatrix> Mul (double)override;

    virtual std::shared_ptr<CMatrix> Gem() override;

    virtual std::ostream &Print(std::ostream &) const override;*/

};
