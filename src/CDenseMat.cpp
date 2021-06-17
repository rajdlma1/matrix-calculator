/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CDenseMat.h"
using namespace std;
CDenseMat::CDenseMat(std::vector<double>& numbers,  size_t& rows, size_t& cols): CMatrix(rows, cols){
    size_t  iRows = 0, iCols = 0;
    m_matrix.emplace_back(move(vector<double>()));
    for(double & number : numbers){
        if (iCols == cols) {
            m_matrix.emplace_back(move(vector<double>()));
            iCols = 0;
            iRows++;
        }
        m_matrix[iRows].push_back(number);
        iCols++;
    }
}