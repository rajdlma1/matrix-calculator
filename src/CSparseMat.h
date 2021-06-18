/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <map>
#include <vector>
#include "CMatrix.h"

class CSparseMat: public CMatrix {
private:
    std::map<std::pair<size_t ,size_t>, double> m_matrix;
public:
    CSparseMat(const std::vector<std::vector<double>> &numbers);

    ~CSparseMat() override = default;


    virtual double getIRowJColValue(const size_t&, const size_t&)const;
    virtual std::vector<double> getIRow(const size_t&)const ;
    virtual std::vector<double> getICol(const size_t&)const ;


    /*virtual std::shared_ptr<CMatrix> Tra ()override;

    virtual std::shared_ptr<CMatrix> Cut ()override;

    virtual std::shared_ptr<CMatrix> Inv ()override;

    virtual std::size_t Rank ()override;

    virtual std::shared_ptr<CMatrix> Mul (double)override ;

    virtual std::shared_ptr<CMatrix> Gem ()override;

    virtual std::ostream& Print (std::ostream&) const override;*/


};