/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <memory>


class CMatrix {

protected:
    size_t m_rows;
    size_t m_cols;

public:
    CMatrix(const size_t& rows, const size_t&cols):m_rows(rows), m_cols(cols){}

    virtual ~CMatrix() = default;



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

