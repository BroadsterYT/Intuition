/*
  ==============================================================================

    ConvoTabs.h
    Created: 9 Sep 2026 1:36:22pm
    Author:  BroDe

  ==============================================================================
*/

#pragma once
#include "ConvoViewport.h"
#include "ItnLookAndFeel.h"
#include "ItnTabbedComponent.h"
#include <JuceHeader.h>


class ConvoTabs : public juce::Component {
public:
    ConvoTabs();
    ~ConvoTabs();

    ConvoViewport* getCurrentViewport();
    juce::String getCurrentViewportConvoId();
    void addViewport(const juce::String& convoId);
    
    void addMessage(
        const juce::String& convoId,
        const juce::String& role,
        const juce::String& message,
        bool createRevealed = false
    );

    void resized() override;

private:
    ItnTabbedComponent tabbedComp;
    juce::OwnedArray<ConvoViewport> viewports;
};
