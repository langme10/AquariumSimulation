/**
 * @file DecorCastle.h
 * @author Logan Langmeyer
 *
 * Class representing a castle
 */
 
#ifndef DECORCASTLE_H
#define DECORCASTLE_H

#include "Item.h"
/**
 * Class representing a castle
 */
class DecorCastle : public Item {
private:

public:
 /// Default constructor (disabled)
 DecorCastle() = delete;

 /// Copy constructor (disabled)
 DecorCastle(const DecorCastle &) = delete;

 /// Assignment operator
 void operator=(const DecorCastle &) = delete;

 DecorCastle(Aquarium* aquarium);
 wxXmlNode* XmlSave(wxXmlNode* node) override;
};



#endif //DECORCASTLE_H
