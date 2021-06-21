/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <memory>
#include <vector>
#include <iostream>
#include <fstream>

/**
 * This class represents matrix.
 */
class CMatrix {

protected:
    /**
     * Count of rows.
     */
    size_t m_rows;
    /**
     * Count of columns.
     */
    size_t m_cols;

public:
    /**
     * Creates CMatrix, set only rows and columns.
     *
     * @param[in] rows Count of rows in matrix.
     *
     * @param[in] columns Count of columns in matrix.
     *
     * @return object CMatrix.
     * */
    CMatrix(const size_t &rows, const size_t &cols) : m_rows(rows), m_cols(cols) {}

    virtual ~CMatrix() = default;

    /**
     * Gets element of matrix on I-row J-column
     *
     * @param[in] iRow Index of row
     *
     *@param[in] iCol Index of column
     *
     * @return Number saved in matrix on I-row J-column position.
     */
    virtual double GetIRowJColValue(const size_t &tiRow, const size_t &iCol) const = 0;

    /**
     * Gets I-row of matrix.
     *
     * @param[in] iRow Index of row.
     *
     * @return Row of matrix.
     */
    virtual std::vector<double> GetIRow(const size_t &iRow) const = 0;

    /**
    * Gets I-column of matrix.
    *
    * @param[in] iCol Index of column.
    *
    * @return Column of matrix.
    */
    virtual std::vector<double> GetICol(const size_t &iCol) const = 0;

    /**
    * Gets count of rows in matrix.
    *
    * @return Count of rows in matrix.
     *
    */
    size_t GetRowCount() const { return m_rows; }

    /**
    * Gets count of columns in matrix.
    *
    * @return Count of columns in matrix.
     *
    */
    size_t GetColCount() const { return m_cols; }

    /**
    * Print matrix.
    *
    * @param[in] oss output stream where to print the Matrix.
    *
    * @return Ostream.
    */
    virtual std::ostream &Print(std::ostream &oss) const = 0;

    /**
    * Write matrix.
    *
    * @param[in] ofs outputFileStream where to write the Matrix.
    *
    * @return OutPutFileStream.
    */
    virtual std::fstream &Write(std::fstream &ofs) const = 0;

};

