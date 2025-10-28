/**
 * @file Fish.cpp
 * @author Logan Langmeyer
 */

#include "pch.h"
#include "Fish.h"
#include <random>
#include "Aquarium.h"

/// Maximum speed in the X direction in
/// in pixels per second
const double MaxSpeedX = 50;

/// Minimum speed in the X direction in
/// pixels per second
const double MinSpeedX = 20;
/// Maximum speed in the Y direction in
/// in pixels per second
const double MaxSpeedY = 50;
/// Minimum speed in the Y direction in
/// pixels per second
const double MinSpeedY = 20;

/**
 * Constructor
 * @param aquarium The aquarium we are in
 * @param filename Filename for the image we use
 */
Fish::Fish(Aquarium *aquarium, const std::wstring &filename) :
    Item(aquarium, filename)
{
    std::uniform_real_distribution<> distribution(MinSpeedX, MaxSpeedX);
    std::uniform_real_distribution<> distributionTwo(MinSpeedY, MaxSpeedY);
    mSpeedX = distribution(aquarium->GetRandom());
    mSpeedY = distributionTwo(aquarium->GetRandom());;
}

/**
 * Handle updates in time of our fish
 *
 * This is called before we draw and allows us to
 * move our fish. We add our speed times the amount
 * of time that has elapsed.
 * @param elapsed Time elapsed since the class call
 */
void Fish::Update(double elapsed)
{
    SetLocation(GetX() + mSpeedX * elapsed,
            GetY() + mSpeedY * elapsed);

    double fishwidth= GetWidth() / 2.0;
    double fishheight = GetHeight() / 2.0;
    double aquaWidth = GetAquarium()->GetWidth();
    double aquaHeight = GetAquarium()->GetHeight();
    if (mSpeedX > 0 && GetX() >= aquaWidth - 10 - fishwidth)
    {
        mSpeedX = -mSpeedX;
        SetMirror(true);
    }


    if (mSpeedX < 0 && GetX() <= 10 + fishwidth)
    {
        mSpeedX = -mSpeedX;
        SetMirror(false);
    }

    if (GetY() <= 10 + fishheight)
    {
        mSpeedY = -mSpeedY;
    }
    else if (GetY() >= aquaHeight - 10 - fishheight)
    {
        mSpeedY = -mSpeedY;
    }

}

/**
 * Save this fish to an XML node
 * @param node The parent node we are going to be a child of
 * @return wxXmlNode that we saved the item into
 */
wxXmlNode* Fish::XmlSave(wxXmlNode* node)
{
    auto itemNode = Item::XmlSave(node);


    itemNode->AddAttribute(L"speedx", wxString::FromDouble(mSpeedX));
    itemNode->AddAttribute(L"speedy", wxString::FromDouble(mSpeedY));

    return itemNode;
}

/**
 * Load the attributes for a fish node.
 *
 * This is the base class version that loads the attributes
 * common to all fish. Override this to load custom attributes
 * for specific fish.
 *
 * @param node The XML node we are loading the fish from
 */
void Fish::XmlLoad(wxXmlNode* node)
{
    Item::XmlLoad(node);


    wxString speedXStr = node->GetAttribute(L"speedx", L"0");
    wxString speedYStr = node->GetAttribute(L"speedy", L"0");

    speedXStr.ToDouble(&mSpeedX);
    speedYStr.ToDouble(&mSpeedY);


    SetMirror(mSpeedX < 0);
}
/**
 * Set the speed of each fish
 * @param speedX
 * @param speedY
 */
void Fish::SetSpeed(double speedX, double speedY)
{
    mSpeedX = speedX;
    mSpeedY = speedY;
}
