/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <map>
#include <vector>
#include "CMatrix.h"

/**
 * This class represents sparse matrices.
 */
class CSparseMat : public CMatrix {
private:
    /**
     * Elements of a Matrix are saved in map with coordinates as key.
     */
    std::map<std::pair<size_t, size_t>, double> m_matrix;
public:
    /**
     * Create sparse matrix from 2D array of elements.
     *
     * @param[in] tmpMat a 2D array represented elements of matrix
     *
     * @return object CSParseMat
     */
    CSparseMat(const std::vector<std::vector<double>> &tmpMat);

    ~CSparseMat() override = default;

    double GetIRowJColValue(const size_t &iRow, const size_t &iCol) const override;

    std::vector<double> GetIRow(const size_t &iRow) const override;

    std::vector<double> GetICol(const size_t &iCol) const override;

    std::ostream &Print(std::ostream &oss) const override;

    std::fstream &Write(std::fstream &iss) const override;
};