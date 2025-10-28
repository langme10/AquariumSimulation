/**
 * @file FishBeta.cpp
 * @author Logan Langmeyer
 */

#include "pch.h"
#include "FishBeta.h"
#include "Aquarium.h"
#include <string>
using namespace std;

/// Fish filename
const wstring FishBetaImageName = L"images/beta.png";

/**
 * Constructor
 * @param aquarium Aquarium this fish is a member of
 */
FishBeta::FishBeta(Aquarium *aquarium) : Fish(aquarium, FishBetaImageName)
{
 std::uniform_real_distribution<> distribution(20, 30);
 double speedX = distribution(aquarium->GetRandom());
 double speedY = distribution(aquarium->GetRandom());
 SetSpeed(speedX, speedY);

}

/**
 * Save this fish to an XML node
 * @param node The parent node we are going to be a child of
 * @return
 */
wxXmlNode* FishBeta::XmlSave(wxXmlNode* node)
{
 auto itemNode = Fish::XmlSave(node);
 itemNode->AddAttribute(L"type", L"beta");

 return itemNode;
}


