/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CCalculator.h"

using namespace std;

bool CCalculator::Add(const std::shared_ptr<CMatrix>&lMat, const std::shared_ptr<CMatrix> & rMat, std::shared_ptr<CMatrix> & resMat) {
    if (lMat->getRowCount() != rMat->getRowCount()
        || lMat->getColCount() != rMat->getColCount())
        return false;
    vector<vector<double>> tmpMat;

    for (size_t iRow = 0; iRow < lMat->getRowCount(); iRow++)
        tmpMat.emplace_back( move( VecAdd( lMat->getIRow(iRow), rMat->getIRow(iRow))));
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Sub(const std::shared_ptr<CMatrix>&lMat, const std::shared_ptr<CMatrix> & rMat, std::shared_ptr<CMatrix> &resMat) {
    if (lMat->getRowCount() != rMat->getRowCount()
        || lMat->getColCount() != rMat->getColCount())
        return false;
    vector<vector<double>> tmpMat;

    for (size_t iRow = 0; iRow < lMat->getRowCount(); iRow++)
        tmpMat.emplace_back( move( VecAdd( lMat->getIRow(iRow), VecMultiplication(rMat->getIRow(iRow), -1))));
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::AlphaMultiplication(const std::shared_ptr<CMatrix> &lMat, const double& alpha, std::shared_ptr<CMatrix> &resMat) {
    vector<vector<double>> tmpMat;
    for(size_t iRow = 0; iRow < lMat->getRowCount(); iRow++)
        tmpMat.emplace_back(move(VecMultiplication(lMat->getIRow(iRow), alpha)));
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::MatMultiplication(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat,
                                    std::shared_ptr<CMatrix> &resMat) {
    if (lMat->getColCount() != rMat->getRowCount())
        return false;
    vector<vector<double>> tmpMat;
    for (size_t iRow = 0; iRow < lMat->getRowCount(); iRow++ )
    {
        vector<double> currentLRow = lMat->getIRow(iRow);
        vector<double>resRow;
        for (size_t iCol = 0; iCol < rMat->getColCount(); iCol++)
            resRow.emplace_back( MatMultiPartialCalculation( currentLRow, rMat->getICol(iCol)));
        tmpMat.emplace_back(resRow);
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Transpose(const std::shared_ptr<CMatrix> &lMat, std::shared_ptr<CMatrix> &resMat) {
    vector<vector<double>> tmpMat;
    for (size_t posCol = 0; posCol < lMat->getColCount(); posCol++)
    {
        vector<double> lCol = lMat->getICol(posCol);
        tmpMat.emplace_back(lCol);
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Merge(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat, std::shared_ptr<CMatrix> & resMat) {
    vector<vector<double>> tmpMat;
    if (lMat->getRowCount() != rMat->getRowCount())
        return false;
    for(size_t iRow = 0; iRow < lMat->getRowCount(); iRow++){
        vector<double> resRow (move(lMat->getIRow(iRow))), rHalfRow (move(rMat->getIRow(iRow)));
        resRow.insert(resRow.end(),rHalfRow.begin(),rHalfRow.end());
        tmpMat.emplace_back(move(resRow));
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Cut(const std::shared_ptr<CMatrix> &lMat, const size_t& lCoord,const size_t& rCoord,const size_t& rowDimension,const size_t& colDimension,  std::shared_ptr<CMatrix> &resMat) {
    size_t rowIdx = PosToIdx(lCoord), colIdx = PosToIdx(rCoord);
    if (!CheckDimension(rowIdx, rowDimension, lMat->getRowCount()) ||
        !CheckDimension(colIdx, colDimension, lMat->getColCount()))
        return false;

    vector<vector<double>> tmpMat;
    for (size_t iRow = rowIdx; iRow < rowDimension; iRow++ ) {
        vector<double> resRow;
        for (size_t iCol = colIdx; iCol < colDimension; iCol++)
            resRow.emplace_back(lMat->getIRowJColValue(iRow,iCol));
        tmpMat.emplace_back(move(resRow));
    }
    resMat = CreateMat(tmpMat);
    return true;
}
bool CCalculator::Gem(const std::shared_ptr<CMatrix> &lMat, std::shared_ptr<CMatrix> &resMat) {
    vector<vector<double>> tmpMat;
    double detPartCalculation = 1;
    CreateTmpMat(lMat, tmpMat);

    for (size_t iRow = 0; iRow<lMat->getRowCount();iRow++){
        for (size_t downShift = 1; tmpMat[iRow][iRow] == 0 &&
                                downShift + iRow < lMat->getRowCount(); downShift++ ){
            swap(tmpMat[iRow], tmpMat[iRow + downShift]);
            detPartCalculation *=-1;
        }
        if (tmpMat[iRow][iRow] == 0)
            detPartCalculation = 0;
        else{
            tmpMat[iRow] = VecMultiplication(tmpMat[iRow], 1/tmpMat[iRow][iRow]);
            detPartCalculation *= tmpMat[iRow][iRow];
            NullICol(tmpMat, iRow);
        }
    }
    resMat = CreateMat(tmpMat);
    return true;
}

vector<double> CCalculator::VecAdd(const std::vector<double> &l1, const std::vector<double> &r1) {
    vector<double> ret;
    for(size_t i = 0; i< l1.size(); i++)
        ret.push_back(l1[i] + r1[i]);
    return ret;
}

vector<double>CCalculator::VecMultiplication(const std::vector<double> &l1,const double& alpha){
    vector<double> ret;
    for(const auto& element: l1)
        ret.push_back(element * alpha);
    return ret;
}

shared_ptr<CMatrix> CCalculator::CreateMat(const std::vector<vector<double>> &tmpMat) {
    shared_ptr<CMatrix> matPtr;
    size_t nNotNull = CountNotNullElements(tmpMat);
    if (nNotNull >= (tmpMat.size() * tmpMat[0].size())/3)
        matPtr = make_shared<CDenseMat>(tmpMat);
    else
        matPtr = make_shared<CSparseMat>(tmpMat);
    return matPtr;

}

double CCalculator::MatMultiPartialCalculation(const std::vector<double> &l, const std::vector<double> &r) {
    double res = 0;
    for(size_t i = 0; i < l.size(); i++)
        res += l[i]*r[i];
    return res;
}

size_t CCalculator::CountNotNullElements(const std::vector<std::vector<double>> &tmpMat) {
    size_t counter = 0;
    for (const auto & row: tmpMat){
        for (const auto & element: row){
            if (element != 0)
                counter++;
        }
    }
    return counter;
}

size_t CCalculator::PosToIdx(const size_t &pos) {
    return pos -1;
}

bool CCalculator::CheckDimension(const size_t & idx, const size_t &nDimension, const size_t &oldDimension) {
    return (oldDimension >= idx + nDimension) && (idx <= oldDimension - 1);
}

void CCalculator::CreateTmpMat(const std::shared_ptr<CMatrix> &matPtr, std::vector<vector<double>> &tmpMat) {
    for (size_t iRow = 0; iRow < matPtr->getRowCount(); iRow++)
        tmpMat.emplace_back(matPtr->getIRow(iRow));
}

void CCalculator::NullICol(std::vector<std::vector<double>>& tmpMat,const size_t& iRowCol) {
    for(size_t iRow = 0; iRow < tmpMat.size(); iRow++){
        if (tmpMat[iRow][iRowCol] == 0 || iRow == iRowCol)
            continue;
        double alpha = -1 * tmpMat[iRow][iRowCol];
        vector<double> subtractedRow = VecMultiplication(tmpMat[iRowCol], alpha);
        tmpMat[iRow] = VecAdd(tmpMat[iRow], subtractedRow);
    }
}

