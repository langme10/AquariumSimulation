/**
 * @file FishAngel.cpp
 * @author Logan Langmeyer
 */

#include "pch.h"
#include "FishAngel.h"
#include "Aquarium.h"
#include <string>
using namespace std;

/// Fish filename
const wstring FishAngelImageName = L"images/angelfish.png";

/**
 * Constructor
 * @param aquarium Aquarium this fish is a member of
 */
FishAngel::FishAngel(Aquarium *aquarium) : Fish(aquarium,FishAngelImageName)
{
 std::uniform_real_distribution<> distribution(50, 100);
 double speedX = distribution(aquarium->GetRandom());
 double speedY = distribution(aquarium->GetRandom());
 SetSpeed(speedX, speedY);

}

/**
 * Save this fish to an XML node
 * @param node The parent node we are going to be a child of
 * @return
 */
wxXmlNode* FishAngel::XmlSave(wxXmlNode* node)
{
 auto itemNode = Fish::XmlSave(node);
 itemNode->AddAttribute(L"type", L"angel");

 return itemNode;
}

