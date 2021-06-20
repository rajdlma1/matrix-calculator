/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CDenseMat.h"
using namespace std;


CDenseMat::CDenseMat(const vector<vector<double>> &numbers)
:CMatrix(numbers.size(), numbers[0].size())
{
    for (auto & row : numbers)
        m_matrix.emplace_back(row);
}

double CDenseMat::getIRowJColValue(const size_t &iRow, const size_t &iCol) const {
    return m_matrix[iRow][iCol];
}

std::vector<double> CDenseMat::getIRow(const size_t &iRow) const {
    return m_matrix[iRow];
}

std::vector<double> CDenseMat::getICol(const size_t &iCol) const {
    vector<double>ret;
    for (const auto & row: m_matrix)
        ret.push_back(row[iCol]);
    return ret;
}

std::ostream &CDenseMat::Print(std::ostream &os) const {
    os << "(";
    for (size_t iRow = 0; iRow < m_rows; iRow++) {
        if (iRow != 0)
            os << ",";
        os << "(";
        for (size_t iCol = 0; iCol < m_cols; iCol++) {
            if (iCol != 0)
                os << ",";
            os << getIRowJColValue(iRow, iCol);
        }

        os << ")";
    }
    os << ")";
    return os;
}

fstream &CDenseMat::Write(fstream & ofs) const {
    ofs << "D {";
    Print(ofs);
    ofs << "}";
    return ofs;
}
