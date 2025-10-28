/**
 * @file FishDovafin.cpp
 * @author Logan Langmeyer
 */
#include "pch.h"
#include "FishDovafin.h"
#include "Aquarium.h"
#include <string>
using namespace std;

/// Fish filename
const wstring FishDovahfinImageName = L"images/dovahfin.png";

/**
 * Constructor
 * @param aquarium Aquarium this fish is a member of
 */
FishDovahfin::FishDovahfin(Aquarium *aquarium) : Fish(aquarium,FishDovahfinImageName)
{
 std::uniform_real_distribution<> distribution(150, 200);
 double speedX = distribution(aquarium->GetRandom());
 double speedY = distribution(aquarium->GetRandom());
 SetSpeed(speedX, speedY);

}
/**
 * Save this fish to an XML node
 * @param node The parent node we are going to be a child of
 * @return
 */
wxXmlNode* FishDovahfin::XmlSave(wxXmlNode* node)
{
 auto itemNode = Fish::XmlSave(node);
 itemNode->AddAttribute(L"type", L"dovahfin");

 return itemNode;
}


