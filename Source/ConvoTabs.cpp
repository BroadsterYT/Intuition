/*
  ==============================================================================

    ConvoTabs.cpp
    Created: 9 Sep 2026 1:36:22pm
    Author:  BroDe

  ==============================================================================
*/

#include "ConvoTabs.h"
#include "ItnFileHelper.h"


ConvoTabs::ConvoTabs() : tabbedComp(juce::TabbedButtonBar::TabsAtTop) {
    setLookAndFeel(&ItnLookAndFeel::getInstance());
    addAndMakeVisible(tabbedComp);
}

ConvoTabs::~ConvoTabs() {
    setLookAndFeel(nullptr);
}

ConvoViewport* ConvoTabs::getCurrentViewport() {
    int tabIndex = tabbedComp.getCurrentTabIndex();
    return viewports[tabIndex];
}

juce::String ConvoTabs::getCurrentViewportConvoId() {
    ConvoViewport* viewport = getCurrentViewport();
    juce::String convoId = viewport->getConvoId();
    return convoId;
}

void ConvoTabs::addViewport(const juce::String& convoId) {
    auto* viewport = viewports.add(new ConvoViewport(convoId));
    tabbedComp.addTab("Test", juce::Colours::transparentBlack, viewport, false);
}

void ConvoTabs::addMessage(
    const juce::String& convoId,
    const juce::String& role,
    const juce::String& message, bool createRevealed
) {
    for (auto* viewport : viewports) {
        if (viewport->getConvoId() == convoId) {
            viewport->addMessage(role, message, createRevealed);
            return;
        }
    }
    DBG("ERROR: Could not add message to conversation with ID " << convoId);
}

void ConvoTabs::resized() {
    tabbedComp.setBounds(getLocalBounds());
}
