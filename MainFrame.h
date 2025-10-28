/**
 * @file MainFrame.h
 * @author Logan Langmeyer
 *
 * The top-level (main) frame of the application
 */
 
#ifndef MAINFRAME_H
#define MAINFRAME_H


/**
 * The top-level (main) frame of the application
 */
class MainFrame : public wxFrame{
private:
 void OnExit(wxCommandEvent& event);
 void OnAbout(wxCommandEvent& event);

public:
 void Initialize();

};



#endif //MAINFRAME_H
