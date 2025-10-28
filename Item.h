/**
 * @file Item.h
 * @author Logan Langmeyer
 *
 *
 */
 
#ifndef ITEM_H
#define ITEM_H




class Aquarium;
/**
 * Class for an item
 */
class Item {
private:
 /// The aquarium this item is contained in
 Aquarium   *mAquarium;

 // Item location in the aquarium
 double  mX = 0;     ///< X location for the center of the item
 double  mY = 0;     ///< Y location for the center of the item

 /// The underlying fish image
 std::unique_ptr<wxImage> mItemImage;

 /// The bitmap we can display for this fish
 std::unique_ptr<wxBitmap> mItemBitmap;

 bool mMirror = false;   ///< True mirrors the item image

public:
 /**
     * The X location of the item
     * @return X location in pixels
     */
 double GetX() const { return mX; }

 /**
  * The Y location of the item
  * @return Y location in pixels
  */
 double GetY() const { return mY; }

 /**
  * Set the item location
  * @param x X location in pixels
  * @param y Y location in pixels
  */
 void SetLocation(double x, double y) { mX = x; mY = y; }
 /// Default constructor (disabled)
 Item() = delete;

 /// Copy constructor (disabled)
 Item(const Item &) = delete;

 /// Assignment operator
 void operator=(const Item &) = delete;
 virtual ~Item();

 /**
     * Draw this item
     * @param dc Device context to draw on
     */
 virtual void Draw(wxDC *dc);
 virtual wxXmlNode* XmlSave(wxXmlNode* node);
 virtual void XmlLoad(wxXmlNode* node);
 void SetMirror(bool m);
 double GetWidth() const;
 double GetHeight() const;

 virtual bool HitTest(int x, int y);
 /**
    * Handle updates for animation
    * @param elapsed The time since the last update
    */
 virtual void Update(double elapsed) {}
 /**
    * Get the pointer to the Aquarium object
    * @return Pointer to Aquarium object
    */
 Aquarium *GetAquarium() { return mAquarium;  }
protected:
 Item(Aquarium *aquarium, const std::wstring &filename);



};



#endif //ITEM_H
