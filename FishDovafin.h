/**
 * @file FishDovafin.h
 * @author Logan Langmeyer
 *
 *
 */
 
#ifndef FISHDOVAHFIN_H
#define FISHDOVAHFIN_H
#include "Item.h"
#include "Fish.h"


/**
 * Class for a fish of type Dovahfin
 */
class FishDovahfin : public Fish{
private:


public:
 /// Default constructor (disabled)
 FishDovahfin() = delete;

 /// Copy constructor (disabled)
 FishDovahfin(const FishDovahfin &) = delete;

 /// Assignment operator
 void operator=(const FishDovahfin &) = delete;

 FishDovahfin(Aquarium* aquarium);
 wxXmlNode* XmlSave(wxXmlNode* node) override;
};



#endif //FISHDOVAHFIN_H
