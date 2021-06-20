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

    void PositionToIndex(size_t &i) const;

public:
    CMatrix(const size_t& rows, const size_t&cols):m_rows(rows), m_cols(cols){}

    virtual ~CMatrix() = default;

    virtual double getIRowJColValue( const size_t& t,  const size_t&)const =0;
    virtual std::vector<double> getIRow( const size_t& t)const =0;
    virtual std::vector<double> getICol( const size_t& t)const =0;
    size_t getRowCount()const {return m_rows;}
    size_t getColCount()const {return m_cols;}
    virtual std::ostream& Print(std::ostream&)const = 0;
    virtual std::fstream& Write (std::fstream&)const = 0;

};

