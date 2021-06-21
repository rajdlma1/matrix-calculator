/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include "CMatrix.h"
#include <vector>


class CDenseMat : public CMatrix {
private:
    std::vector<std::vector<double>> m_matrix; // Matrix represented as 2D ARAY
public:
    explicit CDenseMat(const std::vector<std::vector<double>> &numbers);

    ~CDenseMat() override = default;

    double GetIRowJColValue(const size_t &iRow, const size_t &iCol) const override;

    std::vector<double> GetIRow(const size_t &) const override;

    std::vector<double> GetICol(const size_t &) const override;

    std::ostream &Print(std::ostream &os) const override;

    std::fstream &Write(std::fstream &) const override;

};
