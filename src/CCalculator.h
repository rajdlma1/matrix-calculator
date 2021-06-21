/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include "CMatrix.h"
#include "CSparseMat.h"
#include "CDenseMat.h"

class CCalculator {
private:
    static std::vector<double> VecAdd(const std::vector<double> &, const std::vector<double> &);

    static std::vector<double> VecMultiplication(const std::vector<double> &l1, const double &);

    static size_t CountNotNullElements(const std::vector<std::vector<double>> &tmpMat);

    static double MatMultiPartialCalculation(const std::vector<double> &, const std::vector<double> &);

    static std::shared_ptr<CMatrix> CreateMat(const std::vector<std::vector<double>> &tmpMat);

    static void CreateTmpMat(const std::shared_ptr<CMatrix> &, std::vector<std::vector<double>> &tmpMat);

    static std::shared_ptr<CMatrix> CreateEMat(const size_t &nRwo);

    static size_t PosToIdx(const size_t &);

    static bool CheckDimension(const size_t &, const size_t &, const size_t &);

    static bool isNullVec(const std::vector<double> &vec);

    static double GetRank(const std::shared_ptr<CMatrix> &mat);

    static void NullICol(std::vector<std::vector<double>> &tmpMat, const size_t &iCow);

public:

    static bool Merge(const std::shared_ptr<CMatrix> &, const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &);

    static bool Cut(const std::shared_ptr<CMatrix> &, const size_t &, const size_t &, const size_t &, const size_t &,
                    std::shared_ptr<CMatrix> &);

    static bool Transpose(const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &);

    static bool Invert(const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &);

    static bool Gem(const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &, double &detResult);

    static bool Det(const std::shared_ptr<CMatrix> &, double &);

    static bool Rank(const std::shared_ptr<CMatrix> &, double &);

    static bool AlphaMultiplication(const std::shared_ptr<CMatrix> &, const double &, std::shared_ptr<CMatrix> &);

    static bool
    MatMultiplication(const std::shared_ptr<CMatrix> &, const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &);

    static bool Add(const std::shared_ptr<CMatrix> &, const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &);

    static bool Sub(const std::shared_ptr<CMatrix> &, const std::shared_ptr<CMatrix> &, std::shared_ptr<CMatrix> &);
};