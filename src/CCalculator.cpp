/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/

#include "CCalculator.h"

using namespace std;

bool CCalculator::Add(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat,
                      std::shared_ptr<CMatrix> &resMat) {
    if (lMat->GetRowCount() != rMat->GetRowCount()
        || lMat->GetColCount() != rMat->GetColCount())
        return false;
    vector<vector<double>> tmpMat;

    for (size_t iRow = 0; iRow < lMat->GetRowCount(); iRow++)
        tmpMat.emplace_back(move(VecAdd(lMat->GetIRow(iRow), rMat->GetIRow(iRow))));
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Sub(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat,
                      std::shared_ptr<CMatrix> &resMat) {
    if (lMat->GetRowCount() != rMat->GetRowCount()
        || lMat->GetColCount() != rMat->GetColCount())
        return false;
    vector<vector<double>> tmpMat;

    for (size_t iRow = 0; iRow < lMat->GetRowCount(); iRow++)
        tmpMat.emplace_back(move(VecAdd(lMat->GetIRow(iRow), VecMultiplication(rMat->GetIRow(iRow), -1))));
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::AlphaMultiplication(const std::shared_ptr<CMatrix> &lMat, const double &alpha,
                                      std::shared_ptr<CMatrix> &resMat) {
    vector<vector<double>> tmpMat;
    for (size_t iRow = 0; iRow < lMat->GetRowCount(); iRow++)
        tmpMat.emplace_back(move(VecMultiplication(lMat->GetIRow(iRow), alpha)));
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::MatMultiplication(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat,
                                    std::shared_ptr<CMatrix> &resMat) {
    if (lMat->GetColCount() != rMat->GetRowCount())
        return false;
    vector<vector<double>> tmpMat;
    for (size_t iRow = 0; iRow < lMat->GetRowCount(); iRow++) {
        vector<double> currentLRow = lMat->GetIRow(iRow);
        vector<double> resRow;
        for (size_t iCol = 0; iCol < rMat->GetColCount(); iCol++)
            resRow.emplace_back(MatMultiPartialCalculation(currentLRow, rMat->GetICol(iCol)));
        tmpMat.emplace_back(resRow);
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Transpose(const std::shared_ptr<CMatrix> &lMat, std::shared_ptr<CMatrix> &resMat) {
    vector<vector<double>> tmpMat;
    for (size_t posCol = 0; posCol < lMat->GetColCount(); posCol++) {
        vector<double> lCol = lMat->GetICol(posCol);
        tmpMat.emplace_back(lCol);
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Merge(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat,
                        std::shared_ptr<CMatrix> &resMat) {
    vector<vector<double>> tmpMat;
    if (lMat->GetRowCount() != rMat->GetRowCount())
        return false;
    for (size_t iRow = 0; iRow < lMat->GetRowCount(); iRow++) {
        vector<double> resRow(move(lMat->GetIRow(iRow))), rHalfRow(move(rMat->GetIRow(iRow)));
        resRow.insert(resRow.end(), rHalfRow.begin(), rHalfRow.end());
        tmpMat.emplace_back(move(resRow));
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Split(const std::shared_ptr<CMatrix> &lMat, const size_t &lCoord, const size_t &rCoord,
                        const size_t &rowDimension, const size_t &colDimension, std::shared_ptr<CMatrix> &resMat) {
    size_t rowIdx = PosToIdx(lCoord), colIdx = PosToIdx(rCoord);
    if (!CheckDimension(rowIdx, rowDimension, lMat->GetRowCount()) ||
        !CheckDimension(colIdx, colDimension, lMat->GetColCount()))
        return false;

    vector<vector<double>> tmpMat;
    for (size_t iRow = rowIdx; iRow < rowDimension + rowIdx; iRow++) {
        vector<double> resRow;
        for (size_t iCol = colIdx; iCol < colDimension + colIdx; iCol++)
            resRow.emplace_back(lMat->GetIRowJColValue(iRow, iCol));
        tmpMat.emplace_back(move(resRow));
    }
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Gem(const std::shared_ptr<CMatrix> &lMat, std::shared_ptr<CMatrix> &resMat, double &detResult) {
    vector<vector<double>> tmpMat;
    double det = 1;
    CreateTmpMat(lMat, tmpMat);

    for (size_t iRow = 0; iRow < lMat->GetRowCount(); iRow++) {
        for (size_t downShift = 1; tmpMat[iRow][iRow] == 0 &&
                                   downShift + iRow < lMat->GetRowCount(); downShift++) {
            swap(tmpMat[iRow], tmpMat[iRow + downShift]);
            det *= -1;
        }
        if (tmpMat[iRow][iRow] == 0)
            det = 0;
        else {
            det *= tmpMat[iRow][iRow];
            tmpMat[iRow] = VecMultiplication(tmpMat[iRow], 1 / tmpMat[iRow][iRow]);
            NullICol(tmpMat, iRow);
        }
    }
    detResult = det;
    resMat = CreateMat(tmpMat);
    return true;
}

bool CCalculator::Det(const std::shared_ptr<CMatrix> &lMat, double &detResult) {
    shared_ptr<CMatrix> tmpMat;
    return CCalculator::Gem(lMat, tmpMat, detResult);
}

bool CCalculator::Invert(const std::shared_ptr<CMatrix> &lMat, std::shared_ptr<CMatrix> &resMat) {
    if (lMat->GetColCount() != lMat->GetRowCount())
        return false;
    shared_ptr<CMatrix> eMat = CreateEMat(lMat->GetRowCount()), extendedMat, extendedGemedMat;
    CCalculator::Merge(lMat, eMat, extendedMat);
    double det = 0;
    CCalculator::Gem(extendedMat, extendedGemedMat, det);
    if (det == 0)
        return false;
    CCalculator::Split(extendedGemedMat, 1, lMat->GetRowCount() + 1, lMat->GetRowCount(), lMat->GetRowCount(), resMat);
    return true;
}


vector<double> CCalculator::VecAdd(const std::vector<double> &l1, const std::vector<double> &r1) {
    vector<double> ret;
    for (size_t i = 0; i < l1.size(); i++)
        ret.push_back(l1[i] + r1[i]);
    return ret;
}

vector<double> CCalculator::VecMultiplication(const std::vector<double> &l1, const double &alpha) {
    vector<double> ret;
    for (const auto &element: l1)
        ret.push_back(element * alpha);
    return ret;
}

shared_ptr<CMatrix> CCalculator::CreateMat(const std::vector<vector<double>> &tmpMat) {
    shared_ptr<CMatrix> matPtr;
    size_t nNotNull = CountNotNullElements(tmpMat);
    if (nNotNull >= (tmpMat.size() * tmpMat[0].size()) / 3)
        matPtr = make_shared<CDenseMat>(tmpMat);
    else
        matPtr = make_shared<CSparseMat>(tmpMat);
    return matPtr;

}

double CCalculator::MatMultiPartialCalculation(const std::vector<double> &l, const std::vector<double> &r) {
    double res = 0;
    for (size_t i = 0; i < l.size(); i++)
        res += l[i] * r[i];
    return res;
}

size_t CCalculator::CountNotNullElements(const std::vector<std::vector<double>> &tmpMat) {
    size_t counter = 0;
    for (const auto &row: tmpMat) {
        for (const auto &element: row) {
            if (element != 0)
                counter++;
        }
    }
    return counter;
}

size_t CCalculator::PosToIdx(const size_t &pos) {
    return pos - 1;
}

bool CCalculator::CheckDimension(const size_t &idx, const size_t &nDimension, const size_t &oldDimension) {
    return (oldDimension >= idx + nDimension) && (idx <= oldDimension - 1);
}

void CCalculator::CreateTmpMat(const std::shared_ptr<CMatrix> &matPtr, std::vector<vector<double>> &tmpMat) {
    for (size_t iRow = 0; iRow < matPtr->GetRowCount(); iRow++)
        tmpMat.emplace_back(matPtr->GetIRow(iRow));
}

void CCalculator::NullICol(std::vector<std::vector<double>> &tmpMat, const size_t &iRowCol) {
    for (size_t iRow = 0; iRow < tmpMat.size(); iRow++) {
        if (tmpMat[iRow][iRowCol] == 0 || iRow == iRowCol)
            continue;
        double alpha = -1 * tmpMat[iRow][iRowCol];
        vector<double> subtractedRow = VecMultiplication(tmpMat[iRowCol], alpha);
        tmpMat[iRow] = VecAdd(tmpMat[iRow], subtractedRow);
    }
}

std::shared_ptr<CMatrix> CCalculator::CreateEMat(const size_t &nRow) {
    vector<vector<double>> tmpMat;
    for (size_t iRow = 0; iRow < nRow; iRow++) {
        vector<double> curRow;
        for (size_t iCol = 0; iCol < nRow; iCol++) {
            if (iCol == iRow)
                curRow.push_back(1);
            else
                curRow.push_back(0);
        }
        tmpMat.emplace_back(move(curRow));
    }
    return CreateMat(tmpMat);
}

bool CCalculator::Rank(const std::shared_ptr<CMatrix> &lMat, double &res) {
    double det;
    shared_ptr<CMatrix> gemedMat;
    CCalculator::Gem(lMat, gemedMat, det);
    if (det != 0)
        res = lMat->GetRowCount();
    else
        res = GetRank(gemedMat);
    return true;

}

double CCalculator::GetRank(const std::shared_ptr<CMatrix> &mat) {
    double rank = 0;
    for (size_t iRow = 0; iRow < mat->GetRowCount(); iRow++) {
        if (!isNullVec(mat->GetIRow(iRow)))
            rank++;
    }
    return rank;
}

bool CCalculator::isNullVec(const std::vector<double> &vec) {
    for (const auto &element: vec) {
        if (element != 0)
            return false;
    }
    return true;
}
