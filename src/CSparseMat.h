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
    virtual std::ostream& Print (std::ostream &)const override;
    std::fstream& Write (std::fstream&)const override;
};