/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include "CMatrix.h"
#include "CSparseMat.h"
#include "CDenseMat.h"
/**
 * Does all mathematical calculations with Matrices
 */
class CCalculator {
private:
    /**
     * Addition of the vectors.
     *
     * @param[in] lVec Left Vector.
     *
     * @param[in]  rVec Right Vector.
     *
     * @return Result of Addition.
    */
    static std::vector<double> VecAdd(const std::vector<double> & lVec, const std::vector<double> & rVec);

    /**
     * Multiplication of the vector and alpha number.
     *
     * @param[in] lVec Left vector.
     *
     * @param[in]  alpha number that multiplies vector.
     *
     * @return Result of multiplication.
    */
    static std::vector<double> VecMultiplication(const std::vector<double> &lVc, const double & alpha);

    /**
     * Find out how many not null elements matrix contains.
     *
     * @param[in] tmpMat 2D array Matrix.
     *
     * @return Count of not null elements.
    */
    static size_t CountNotNullElements(const std::vector<std::vector<double>> &tmpMat);

    /**
     * Multiplication of vectors.
     *
     * @param[in] lVec Left Vector.
     *
     * @param[in]  rVec Right Vector.
     *
     * @return Result of multiplication.
    */
    static double MatMultiPartialCalculation(const std::vector<double> &, const std::vector<double> &);

    /**
     * Create Matrix from 2D array tmpMat
     *
     * @param[in] tmpMat 2D array matrix.
     *
     * @return Pointer of CMatrix  pointing to result matrix.
    */
    static std::shared_ptr<CMatrix> CreateMat(const std::vector<std::vector<double>> &tmpMat);

    /**
     * Create 2D array tmpMat from pointer to CMatrix.
     *
     * @param[in] ptrMat Pointer to CMatrix.
     *
     * @param[out] tmpMat 2D array matrix.
    */
    static void CreateTmpMat(const std::shared_ptr<CMatrix> & ptrMat, std::vector<std::vector<double>> &tmpMat);

    /**
     * Create Unit (E) Matrix with nRow rows and nRows columns.
     *
     * @param[in] nRow count of rows in E.
     *
     * @return Pointer of CMatrix  pointing to result E matrix.
    */
    static std::shared_ptr<CMatrix> CreateEMat(const size_t &nRow);

    /**
     * From position number makes index number.
     *
     * @param[in] pos Number Position.
     *
     * @return Number index.
    */
    static size_t PosToIdx(const size_t & pos);

    /**
     * Check rightness of dimensions when new matrix should be part of old One.
     *
     * @param[in] idx Number index.
     *
     * @param[in] nDim Number new dimension.
     *
     * @param[in] oldDim Number old dimension.
     *
     * @return Dimensions alright TRUE, otherwise False.
    */
    static bool CheckDimension(const size_t & idx, const size_t & nDim, const size_t & oldDim);

    /**
     * Check if given vec is null vector.
     *
     * @param[in] vec Checked vector.
     *
     * @return Is Null vector TRUE, otherwise False.
    */
    static bool isNullVec(const std::vector<double> &vec);

    /**
     * Calculates rank of matrix.
     *
     * @param[in] ptrMat Pointer pointing to matrix.
     *
     * @return Value of Matrix's rank.
    */
    static double GetRank(const std::shared_ptr<CMatrix> &ptrMat);

    /**
     * In iCow-column null every element except for element on iCow position.
     *
     * @param[in,out] tmpMat 2D array Matrix.
     *
     * @param[in] iCow Index of column and index of not null element.
    */
    static void NullICol(std::vector<std::vector<double>> &tmpMat, const size_t &iCow);

public:

    /**
     * Merges two CMatrices.
     *
     * @param[in] lMat Pointer pointing to matrix.
     *
     * @param[in] rMat Pointer pointing to matrix.
     *
     * @param[out] resMat Pointer pointing to matrix.
     *
     * @return Value of Matrix's rank.
    */
    static bool Merge(const std::shared_ptr<CMatrix> &lMat, const std::shared_ptr<CMatrix> &rMat, std::shared_ptr<CMatrix> &resMat);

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