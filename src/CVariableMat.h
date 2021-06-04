/**
 * @author Martin Rajdl <rajdlma1@fit.cvut.cz>
*/


#pragma once

#include "CMatrix.h"

class CVariableMat: public CMatrix {
    std::string m_name;
    std::shared_ptr<CMatrix> m_matrix;
public:
    CVariableMat(): CMatrix(){}

    ~CVariableMat() override = default;

    virtual std::shared_ptr<CMatrix> Tra ()override;

    virtual std::shared_ptr<CMatrix> Cut ()override;

    virtual std::shared_ptr<CMatrix> Inv ()override;

    virtual std::size_t Rank ()override;

    virtual std::shared_ptr<CMatrix> Gem ()override;

    virtual std::ostream& Print (std::ostream&) const override;

};


