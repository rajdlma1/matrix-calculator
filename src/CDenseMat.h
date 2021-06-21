/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#pragma once

#include "CMatrix.h"
#include <vector>

/**
 * This class represents Dense matrices.
 */
class CDenseMat : public CMatrix {
private:
    /**
     * Elements of a Matrix are saved in 2D array.
     */
    std::vector<std::vector<double>> m_matrix;
public:
    /**
     * Create sparse matrix from 2D array of elements.
     *
     * @param[in] tmpMat a 2D array represented elements of matrix
     *
     * @return object CSParseMat
     */
    explicit CDenseMat(const std::vector<std::vector<double>> &numbers);

    ~CDenseMat() override = default;

    double GetIRowJColValue(const size_t &iRow, const size_t &iCol) const override;

    std::vector<double> GetIRow(const size_t &) const override;

    std::vector<double> GetICol(const size_t &) const override;

    std::ostream &Print(std::ostream &os) const override;

    std::fstream &Write(std::fstream &) const override;

};
