/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <memory>
#include <vector>
#include <iostream>
#include <fstream>

class CMatrix {

protected:
    size_t m_rows;
    size_t m_cols;

public:
    CMatrix(const size_t &rows, const size_t &cols) : m_rows(rows), m_cols(cols) {}

    virtual ~CMatrix() = default;

    virtual double GetIRowJColValue(const size_t &t, const size_t &) const = 0;

    virtual std::vector<double> GetIRow(const size_t &t) const = 0;

    virtual std::vector<double> GetICol(const size_t &t) const = 0;

    size_t GetRowCount() const { return m_rows; }

    size_t GetColCount() const { return m_cols; }

    virtual std::ostream &Print(std::ostream &) const = 0;

    virtual std::fstream &Write(std::fstream &) const = 0;

};

