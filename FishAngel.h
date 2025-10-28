/**
 * @file FishAngel.h
 * @author Logan Langmeyer
 *
 * Class for a fish of type Angel fish
 */
 
#ifndef FISHANGEL_H
#define FISHANGEL_H
#include "Item.h"
#include "Fish.h"


/**
 * Class for a fish of type Angel fish
 */
class FishAngel : public Fish{
private:

public:
 /// Default constructor (disabled)
 FishAngel() = delete;

 /// Copy constructor (disabled)
 FishAngel(const FishAngel &) = delete;

 /// Assignment operator
 void operator=(const FishAngel &) = delete;

 FishAngel(Aquarium* aquarium);
 wxXmlNode* XmlSave(wxXmlNode* node) override;
};


#endif //FISHANGEL_H
