/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CSparseMat.h"

using namespace std;

CSparseMat::CSparseMat(const vector<vector<double>> &numbers)
        : CMatrix(numbers.size(), numbers[0].size()) {

    for (size_t iRow = 0; iRow < numbers.size(); iRow++) {
        for (size_t iCol = 0; iCol < m_cols; iCol++) {
            if (numbers[iRow][iCol] != 0)
                m_matrix.emplace(make_pair(iRow, iCol), numbers[iRow][iCol]);
        }
    }
}

std::vector<double> CSparseMat::GetIRow(const size_t &i) const {
    vector<double> ret;
    for (size_t iRow = 0; iRow < m_rows; iRow++) {
        auto it = m_matrix.find(make_pair(iRow, i));
        if (it == m_matrix.end())
            ret.push_back(0);
        else
            ret.push_back(it->second);
    }
    return ret;
}

std::vector<double> CSparseMat::GetICol(const size_t &i) const {
    vector<double> ret;
    for (size_t iCol = 0; iCol < m_cols; iCol++) {
        auto it = m_matrix.find(make_pair(i, iCol));
        if (it == m_matrix.end())
            ret.push_back(0);
        else
            ret.push_back(it->second);
    }
    return ret;
}

double CSparseMat::GetIRowJColValue(const size_t &iRow, const size_t &iCol) const {
    double ret;
    auto it = m_matrix.find(make_pair(iRow, iCol));
    if (it == m_matrix.end())
        ret = 0;
    else
        ret = it->second;
    return ret;
}

std::ostream &CSparseMat::Print(std::ostream &os) const {
    os << "(";
    for (size_t iRow = 0; iRow < m_rows; iRow++) {
        if (iRow != 0)
            os << ",";
        os << "(";
        for (size_t iCol = 0; iCol < m_cols; iCol++) {
            if (iCol != 0)
                os << ",";
            os << GetIRowJColValue(iRow, iCol);
        }

        os << ")";
    }
    os << ")";
    return os;
}

std::fstream &CSparseMat::Write(std::fstream &ofs) const {
    size_t cnt = 0;
    ofs << "S {" << "(" << m_rows << ',' << m_cols << ")" << "(";
    for (const auto &element: m_matrix) {
        if (cnt != 0)
            ofs << ",";
        ofs << "(" << element.first.first << "," << element.first.first << ")" << element.second;
        cnt++;
    }
    ofs << ")" << "}";
    return ofs;
}

