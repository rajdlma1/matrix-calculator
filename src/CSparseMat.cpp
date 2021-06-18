/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CSparseMat.h"

using namespace std;

CSparseMat::CSparseMat(const vector<vector<double>> &numbers)
        :CMatrix(numbers.size(), numbers[0].size())
{
    size_t iRow = 0;
    for (auto & row : numbers)
    {
        for(size_t iCol = 0; iCol < m_cols; iCol++)
            if (numbers[iRow][iCol] != 0)
                m_matrix.emplace(make_pair(iRow, iCol), numbers[iRow][iCol]);
    }
}