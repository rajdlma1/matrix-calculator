/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CDenseMat.h"

CDenseMat::CDenseMat(std::vector<double>& numbers,  size_t& rows, size_t& cols): CMatrix(rows, cols){
    size_t  iRows = 0, cAdded;
    for(double & number : numbers){
        for (cAdded = 0; cAdded < cols; cAdded++)
            m_matrix[iRows].push_back(number);
        iRows++;
    }
}