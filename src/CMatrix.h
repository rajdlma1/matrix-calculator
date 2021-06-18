/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <memory>
#include <vector>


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

    /*virtual std::shared_ptr<CMatrix> Tra () = 0;

    virtual std::shared_ptr<CMatrix> Cut () = 0;

    virtual std::shared_ptr<CMatrix> Inv () = 0;

    virtual std::size_t Rank () = 0;

    virtual std::shared_ptr<CMatrix> Gem () = 0;

    virtual std::shared_ptr<CMatrix> Mul (double) = 0;

    virtual std::ostream& Print (std::ostream&) const = 0;

    friend std::ostream& operator << (std::ostream& os, const CMatrix& x){
        x.Print(os);return os;
    }*/

};

