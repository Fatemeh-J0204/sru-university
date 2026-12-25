
#ifndef NATIONALCARD_H
#define NATIONALCARD_H

#include "Document.h"
#include <string>

class NationalCard : public Document
{
private:
    std::string nationalID;

public:
    NationalCard();
    explicit NationalCard(const std::string& id);
    virtual ~NationalCard();

    void setNationalID(const std::string& id);
    std::string getNationalID() const;

    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;
    Document* clone() const override;
};

#endif
