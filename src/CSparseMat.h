/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/
#pragma once

#include <map>
#include "CMatrix.h"

class CSparseMat: public CMatrix {
private:
    std::map<std::pair<size_t ,size_t>, double> m_matrix;
public:
    CSparseMat(): CMatrix(){}

    ~CSparseMat() override = default;

    virtual std::shared_ptr<CMatrix> Tra ()override;

    virtual std::shared_ptr<CMatrix> Cut ()override;

    virtual std::shared_ptr<CMatrix> Inv ()override;

    virtual std::size_t Rank ()override;

    virtual std::shared_ptr<CMatrix> Mul (double)override ;

    virtual std::shared_ptr<CMatrix> Gem ()override;

    virtual std::ostream& Print (std::ostream&) const override;

};