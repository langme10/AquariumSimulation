/**
 * @file AquariumView.cpp
 * @author Logan Langmeyer
 */
#include "pch.h"
#include "AquariumView.h"
#include <wx/dcbuffer.h>
#include "ids.h"
#include "FishBeta.h"
#include "FishAngel.h"
#include <algorithm>
#include "Aquarium.h"
#include "DecorCastle.h"
#include "FishDovafin.h"

using namespace std;

/// Frame duration in milliseconds
const int FrameDuration = 30;


/**
 * Initialize the aquarium view class.
 * @param parent The parent window for this class
 */
void AquariumView::Initialize(wxFrame* parent)
{
 Create(parent, wxID_ANY);
 SetBackgroundStyle(wxBG_STYLE_PAINT);
 Bind(wxEVT_PAINT, &AquariumView::OnPaint, this);
 parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddFishBetaFish, this, IDM_ADDFISHBETA);
 parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddFishAngelFish, this, IDM_ADDFISHANGEL);
 parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddFishDovahfin, this, IDM_ADDFISHDOVAHFIN);
 parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddCastle, this, IDM_ADDCASTLE);
 Bind(wxEVT_LEFT_DOWN, &AquariumView::OnLeftDown, this);
 Bind(wxEVT_LEFT_UP, &AquariumView::OnLeftUp, this);
 Bind(wxEVT_MOTION, &AquariumView::OnMouseMove, this);
 parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnFileSaveAs, this, wxID_SAVEAS);
 parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnFileOpen, this, wxID_OPEN);
 mTimer.SetOwner(this);
 mTimer.Start(FrameDuration);
 Bind(wxEVT_TIMER, &AquariumView::OnTimer, this);
 mStopWatch.Start();

}

/**
 * Paint event, draws the window.
 * @param event Paint event object
 */
void AquariumView::OnPaint(wxPaintEvent& event)
{
 // Compute the time that has elapsed
 // since the last call to OnPaint.
 auto newTime = mStopWatch.Time();
 auto elapsed = (double)(newTime - mTime) * 0.001;
 mTime = newTime;

 mAquarium.Update(elapsed);
 wxAutoBufferedPaintDC dc(this);

 wxBrush background(*wxWHITE);
 dc.SetBackground(background);
 dc.Clear();

 mAquarium.OnDraw(&dc);
}
/**
 * Menu hander for Add Fish>Beta Fish
 * @param event Mouse event
 */
void AquariumView::OnAddFishBetaFish(wxCommandEvent& event)
{
 auto fish = make_shared<FishBeta>(&mAquarium);
 mAquarium.Add(fish);
 Refresh();

}
/**
 * Menu hander for Add Fish>Angel Fish
 * @param event Mouse event
 */
void AquariumView::OnAddFishAngelFish(wxCommandEvent& event)
{
 auto fish = make_shared<FishAngel>(&mAquarium);
 mAquarium.Add(fish);
 Refresh();
}
/**
 * Menu hander for Add Fish>Dovahfin Fish
 * @param event Mouse event
 */
void AquariumView::OnAddFishDovahfin(wxCommandEvent& event)
{
 auto fish = make_shared<FishDovahfin>(&mAquarium);
 mAquarium.Add(fish);
 Refresh();
}
/**
 * Menu hander for Add Castle
 * @param event Mouse event
 */
void AquariumView::OnAddCastle(wxCommandEvent& event)
{
 auto fish = make_shared<DecorCastle>(&mAquarium);
 mAquarium.Add(fish);
 Refresh();
}


/**
 * Handle the left mouse button down event
 * @param event
 */
void AquariumView::OnLeftDown(wxMouseEvent &event)
{
 mGrabbedItem = mAquarium.HitTest(event.GetX(), event.GetY());
 if (mGrabbedItem != nullptr)
 {
  // We have selected an item
  // Move it to the end of the list of items
  // you'll need code here to do that...
  mAquarium.MoveItemToListEnd(mGrabbedItem);

 }
}

/**
* Handle the left mouse button down event
* @param event
*/
void AquariumView::OnLeftUp(wxMouseEvent &event)
{
 OnMouseMove(event);
}

/**
* Handle the left mouse button down event
* @param event
*/
void AquariumView::OnMouseMove(wxMouseEvent &event)
{
 // See if an item is currently being moved by the mouse
 if (mGrabbedItem != nullptr)
 {
  // If an item is being moved, we only continue to
  // move it while the left button is down.
  if (event.LeftIsDown())
  {
   mGrabbedItem->SetLocation(event.GetX(), event.GetY());
  }
  else
  {
   // When the left button is released, we release the
   // item.
   mGrabbedItem = nullptr;
  }

  // Force the screen to redraw
  Refresh();
 }
}
/**
* Handle the File save as event
* @param event
*/
void AquariumView::OnFileSaveAs(wxCommandEvent& event)
{
 wxFileDialog saveFileDialog(this, L"Save Aquarium file", L"", L"",
            L"Aquarium Files (*.aqua)|*.aqua", wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
 if (saveFileDialog.ShowModal() == wxID_CANCEL)
 {
  return;
 }

 auto filename = saveFileDialog.GetPath();
 mAquarium.Save(filename);


}

/**
 * File>Open menu handler
 * @param event Menu event
 */
void AquariumView::OnFileOpen(wxCommandEvent& event)
{
 wxFileDialog loadFileDialog(this, L"Load Aquarium file", L"", L"",
         L"Aquarium Files (*.aqua)|*.aqua", wxFD_OPEN);
 if (loadFileDialog.ShowModal() == wxID_CANCEL)
 {
  return;
 }

 auto filename = loadFileDialog.GetPath();
 mAquarium.Load(filename);
 Refresh();

}

/**
* Handle the timer event
* @param event
*/
void AquariumView::OnTimer(wxTimerEvent &event)
{
    Refresh();
}