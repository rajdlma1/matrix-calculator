/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CSparseMat.h"

using namespace std;
CSparseMat::CSparseMat(std::vector<double> &numbers, size_t &rows, size_t &cols):CMatrix(rows, cols)
{
    size_t iRows = 0;
    for(double & number : numbers){
        for (size_t iCols = 0; iCols < cols; iCols++) {
            if (number != 0)
                m_matrix.emplace(make_pair(iRows, iCols), number);
        }
        iRows++;
    }
}
