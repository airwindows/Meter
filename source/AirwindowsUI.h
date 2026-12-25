// AirwindowsUI by Chris Johnson
// Initial seed code for the meter created by Paul Walker on 8/23/21.

#ifndef AIRWINDOWSUI_H
#define AIRWINDOWSUI_H
#include "PluginProcessor.h"


class AirwindowsLookAndFeel : public juce::LookAndFeel_V4
{
public:

    AirwindowsLookAndFeel()
    {
        setColour(juce::Slider::backgroundColourId, juce::Colours::red);
        setColour(juce::Slider::thumbColourId, juce::Colours::grey);
        setColour(juce::Slider::trackColourId, juce::Colours::grey);
        setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::grey);
        setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::black); //track after thumb
        setColour(juce::Slider::textBoxTextColourId, juce::Colours::grey);
        setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::grey);
        setColour(juce::Slider::textBoxHighlightColourId, juce::Colours::grey);
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::grey);
        setColour(juce::TextButton::buttonColourId, juce::Colours::lightgrey);
        setColour(juce::TextButton::buttonOnColourId, juce::Colours::lightgrey);
        setColour(juce::TextButton::textColourOffId, juce::Colours::grey);
        setColour(juce::TextButton::textColourOnId, juce::Colours::grey);
        setColour(juce::ResizableWindow::backgroundColourId, juce::Colours::lightgrey);
        
        juce::String newWidth = juce::String(); juce::String namedWidth = JucePlugin_Name; namedWidth.append("Width",1024);
        juce::String newHeight = juce::String(); juce::String namedHeight = JucePlugin_Name; namedHeight.append("Height",1024);
        juce::String namedFont = JucePlugin_Name; namedFont.append("Font",1024);
        juce::String newColour = juce::String(); juce::String namedColour = JucePlugin_Name; namedColour.append("Colour",1024);
        juce::String newImage = juce::String(); juce::String namedImage = JucePlugin_Name; namedImage.append("Image",1024);
        juce::String newApplyTrackColourAmount = juce::String(); juce::String namedApplyTrackColourAmount = JucePlugin_Name; namedApplyTrackColourAmount.append("TrackColourAmount",1024);
        juce::String newLEDColour = juce::String(); juce::String namedLEDColour = JucePlugin_Name; namedLEDColour.append("LEDColour",1024);
        juce::String newKnobMode = juce::String(); juce::String namedKnobMode = JucePlugin_Name; namedKnobMode.append("KnobMode",1024);
        juce::String newInterpolation = juce::String(); juce::String namedInterpolation = JucePlugin_Name; namedInterpolation.append("Interpolation",1024);
        juce::String newTilt = juce::String(); juce::String namedTilt = JucePlugin_Name; namedInterpolation.append("Tilt",1024);

        juce::File customSettings = juce::File::getSpecialLocation(juce::File::SpecialLocationType::userDocumentsDirectory).getChildFile("Airwindows").getChildFile("AirwindowsGlobals.txt");
        juce::String xmlFile = customSettings.loadFileAsString();
        std::unique_ptr<juce::XmlElement> body (juce::XmlDocument::parse (xmlFile));
        if ((xmlFile != juce::String()) && (xmlFile.length() > 0)) {
            for (auto* e : body->getChildIterator()) {
                if (e->hasTagName ("option")) { // find the "PARAM" sub-element
                    juce::String attributeValueAsString = e->getStringAttribute("id");
                    if (attributeValueAsString.equalsIgnoreCase("userWidth") && newWidth == juce::String()) newWidth = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedWidth)) newWidth = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userHeight") && newHeight == juce::String()) newHeight = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedHeight)) newHeight = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userFont") && newFont == juce::String()) newFont = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedFont)) newFont = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userColour") && newColour == juce::String()) newColour = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedColour)) newColour = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userImage") && newImage == juce::String()) newImage = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedImage)) {newImage = e->getStringAttribute("value"); usingNamedImage = true;}
                    if (attributeValueAsString.equalsIgnoreCase("userTrackColourAmount") && newApplyTrackColourAmount == juce::String()) newApplyTrackColourAmount = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedApplyTrackColourAmount)) newApplyTrackColourAmount = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userLEDColour") && newLEDColour == juce::String()) newLEDColour = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedLEDColour)) newLEDColour = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userKnobMode") && newKnobMode == juce::String()) newKnobMode = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedKnobMode)) newKnobMode = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userInterpolation") && newInterpolation == juce::String()) newInterpolation = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedInterpolation)) newInterpolation = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase("userTilt") && newTilt == juce::String()) newTilt = e->getStringAttribute("value");
                    if (attributeValueAsString.equalsIgnoreCase(namedTilt)) newTilt = e->getStringAttribute("value");
                }
            }
            body.release();
        }
        
        juce::File customBackground = juce::File::getSpecialLocation(juce::File::SpecialLocationType::userDocumentsDirectory).getChildFile("Airwindows").getChildFile (newImage);
        if (customBackground.existsAsFile()) {
            backgroundImage = juce::ImageFileFormat::loadFrom(juce::File(customBackground));
            blurImage = backgroundImage.rescaled(3, 3);
         }
        userWidth = newWidth.getIntValue(); if (userWidth < 8 || userWidth > 16386) userWidth = 1080;
        userHeight = newHeight.getIntValue(); if (userHeight < 8 || userHeight > 16386) userHeight = 720;
        //if you've not specified anything or your settings are crazy enough we go with defaults
        
        bool TARGET_WIN32 = false;
        bool TARGET_MAC = false;
#ifdef JUCE_WINDOWS
        TARGET_WIN32 = true;
#endif
#ifdef JUCE_MAC
        TARGET_MAC = true;
#endif
        if (newColour.length() > 0) { //something has been specified, could be anything
            useToneColor = newColour.equalsIgnoreCase("tonecolor");
            if (newColour.equalsIgnoreCase("darkmode")) {//specify it and you get it (even if system is different)
                if (TARGET_WIN32) defaultColour = juce::Colour(0xFF1A1A1A);//XP Zune 0xFF1A1A1A
                else defaultColour = juce::Colour(0xFF1C1C1E);//macOS dark mode 0xFF1C1C1E
            } else {
                if (newColour.equalsIgnoreCase("lightmode")) {//specify it and you get it (even if system is different)
                    if (TARGET_MAC) defaultColour = juce::Colour(0xFFF2F2F7);//macOS lightmode 0xFFF2F2F7
                    else defaultColour = juce::Colours::white;
                } else { //give what's being specified if at all possible, or just grey if the color is unknown
                    defaultColour = juce::Colours::findColourForName(newColour, juce::Colours::lightgrey);
                }
            }
        } else { //fall back through to default, nothing has been specified or there's no AirwindowsGlobals.txt
            if (juce::Desktop::getInstance().isDarkModeActive()) {//whatever the system, user's running dark mode
                if (TARGET_WIN32) defaultColour = juce::Colour(0xFF1A1A1A);//XP Zune 0xFF1A1A1A
                else defaultColour = juce::Colour(0xFF1C1C1E);//macOS dark mode 0xFF1C1C1E
            } else defaultColour = juce::Colours::lightgrey; //nothing specified AND not dark mode: light grey will set off the meter better :)
        } //and we have now sorted out all the color variations
        applyTrackColour = fmax(fmin(newApplyTrackColourAmount.getFloatValue(),1.0f),0.0f);
        LEDColour = juce::Colours::findColourForName(newLEDColour, juce::Colours::red);
        applyTilt = fmax(fmin(newTilt.getFloatValue(),1.0f),0.0f) * 0.5f; //value is 0-1 but in use it's 0-0.5

        knobMode = 1; //defaults to vertical 'cos I was told to
        if (newKnobMode.equalsIgnoreCase("rotary")) knobMode = 0;
        if (newKnobMode.equalsIgnoreCase("airwindows")) knobMode = 0;
        if (newKnobMode.equalsIgnoreCase("realistic")) knobMode = 0;
        if (newKnobMode.equalsIgnoreCase("vertical")) knobMode = 1;
        if (newKnobMode.equalsIgnoreCase("up and down")) knobMode = 1;
        if (newKnobMode.equalsIgnoreCase("up-and-down")) knobMode = 1;
        if (newKnobMode.equalsIgnoreCase("normal")) knobMode = 1; //I'm told vertical is customary ;)
        if (newKnobMode.equalsIgnoreCase("default")) knobMode = 1; // so here ya go ;)
        if (newKnobMode.equalsIgnoreCase("horizontal")) knobMode = 2;
        if (newKnobMode.equalsIgnoreCase("sideways")) knobMode = 2;
        if (newKnobMode.equalsIgnoreCase("horizontalvertical")) knobMode = 3;
        if (newKnobMode.equalsIgnoreCase("verticalhorizontal")) knobMode = 3;
        if (newKnobMode.equalsIgnoreCase("horizontal-vertical")) knobMode = 3;
        if (newKnobMode.equalsIgnoreCase("vertical-horizontal")) knobMode = 3;
        if (newKnobMode.equalsIgnoreCase("diagonal")) knobMode = 3;
        if (newKnobMode.equalsIgnoreCase("both")) knobMode = 3;

        alfInterpolation = 2; //defaults to bicubic 'cloud' interpolation
        if (newInterpolation.equalsIgnoreCase("none")) alfInterpolation = 0;
        if (newInterpolation.equalsIgnoreCase("off")) alfInterpolation = 0;
        if (newInterpolation.equalsIgnoreCase("nearestneighbor")) alfInterpolation = 0;
        if (newInterpolation.equalsIgnoreCase("nearest-neighbor")) alfInterpolation = 0;
        if (newInterpolation.equalsIgnoreCase("nearest neighbor")) alfInterpolation = 0; //variations on mondrian-meter
        if (newInterpolation.equalsIgnoreCase("bilinear")) alfInterpolation = 1; //option for softer definition
     }
    int userWidth;
    int userHeight;
    juce::Colour defaultColour = juce::Colours::lightgrey;
    juce::Image backgroundImage = juce::Image();
    juce::Image blurImage = juce::Image();
    juce::String newFont = juce::String();
    bool usingNamedImage = false;
    bool useToneColor = false;
    float applyTrackColour = 0.5;
    juce::Colour LEDColour = juce::Colours::red;
    int knobMode;
    int alfInterpolation;
    float applyTilt = 0.0;
};

struct AirwindowsMeter : public juce::Component
{
    void mouseDown(const juce::MouseEvent &event) override;
    void paint(juce::Graphics &g) override;

    static constexpr int dataPoints = 5151;
    static constexpr int totalBins = 14;
    static constexpr int totalBar = 20;
    juce::Colour backdropColour = juce::Colours::white;
    juce::Colour cachedColour = juce::Colours::white;
    juce::Colour pluginColour = juce::Colours::white; //will be set to the plugin's background color: for blanking the tonecolor bars
    int displayWidth = 1280;
    int displayHeight = 720;
    unsigned long dataPosition = 0;
    float peakBar = 0.0f;
    float slewBar = 0.0f;
    float bassBar = 0.0f;
    float peakBarWidth = 0.0f;
    float slewBarWidth = 0.0f;
    float bassBarWidth = 0.0f;
    double wideFlash = 0.0;
    float totalDotWeight = 0.0f;
    float highestDotWeight = 1.0f;
    double cumulativePlus = 0.0;
    double durationPlus = 32.0;
    double blackLine = 0.0;
    double scoreNub = 0.0;
    bool indicateUp = false;
    float animateUp = 32.0;
    double cumulativeUp = 0.0;
    double durationUp = 32.0;
    double previousNub = 0.0;
    juce::String totalPackage = juce::String();
    double numberScore = 10000.0;
    juce::String bonusScore = juce::String();
    juce::String directions = juce::String();
    float directionsOpacity;
    juce::String power = juce::String();
    juce::String detail = juce::String();
    juce::String authority = juce::String();
    double storeR;
    double storeG;
    double storeB; //these are used ONLY to draw colors on screen
    double outputR;
    double outputG;
    double outputB; //these get values applied to them to produce scores
    double cyanFix; //need this to run inside a switch statement
    double outputMax;
    double outputMin;
    double gradientMin; //need the simpler form for GFX
    double outputVol;
    double outputShift;
    double sustainedClip;
    bool meterPlaying;
    bool meterHasReset = false;
    
    std::array<float, totalBins+2> peakTrack; //arrays can be counted from zero and have X elements
    std::array<float, totalBins+2> slewTrack; //there's a place where Meter works with <= totalBins
    std::array<float, totalBins+2> bassTrack; //let's make sure the arrays don't exceed their boundaries
    
    std::array<float, totalBar+2> barBins; //we are storing all dots drawn on the color bar, to grade for evenness
    
    std::array<float, dataPoints+2> dataPL;
    std::array<float, dataPoints+2> dataPR;
    std::array<float, dataPoints+2> dataSL;
    std::array<float, dataPoints+2> dataSR;
    std::array<float, dataPoints+2> dataZL;
    std::array<float, dataPoints+2> dataZR;
    std::array<float, dataPoints+2> dataBSL;
    std::array<float, dataPoints+2> dataBSR;
    std::array<float, dataPoints+2> dataBRL;
    std::array<float, dataPoints+2> dataBRR;
    std::array<float, dataPoints+2> dataBZL;
    std::array<float, dataPoints+2> dataBZR;
    std::array<float, dataPoints+2> dataDSL;
    std::array<float, dataPoints+2> dataDSR;
    std::array<float, dataPoints+2> dataDRL;
    std::array<float, dataPoints+2> dataDRR;
    std::array<float, dataPoints+2> dataDZL;
    std::array<float, dataPoints+2> dataDZR;
    std::array<float, dataPoints+2> backR;//backdrop red channel: loud
    std::array<float, dataPoints+2> backG;//backdrop green channel: bright
    std::array<float, dataPoints+2> backB;//backdrop blue channel: bass
    std::array<float, dataPoints+2> backK;//backdrop black dot for balance
    std::array<float, dataPoints+2> backP;//backdrop position of balance

    void pushPeakL(float X) {dataPL[dataPosition] = X; dataPL[dataPosition+1] = X;}
    void pushPeakR(float X) {dataPR[dataPosition] = X; dataPR[dataPosition+1] = X;}
    void pushSlewL(float X) {dataSL[dataPosition] = X; dataSL[dataPosition+1] = X;}
    void pushSlewR(float X) {dataSR[dataPosition] = X; dataSR[dataPosition+1] = X;}
    void pushZeroL(float X) {dataZL[dataPosition] = X; dataZL[dataPosition+1] = X;}
    void pushZeroR(float X) {dataZR[dataPosition] = X; dataZR[dataPosition+1] = X;}
    void pushBSLWL(float X) {dataBSL[dataPosition] = X; dataBSL[dataPosition+1] = X;}
    void pushBSLWR(float X) {dataBSR[dataPosition] = X; dataBSR[dataPosition+1] = X;}
    void pushBRMSL(float X) {dataBRL[dataPosition] = X; dataBRL[dataPosition+1] = X;}
    void pushBRMSR(float X) {dataBRR[dataPosition] = X; dataBRR[dataPosition+1] = X;}
    void pushBZERL(float X) {dataBZL[dataPosition] = X; dataBZL[dataPosition+1] = X;}
    void pushBZERR(float X) {dataBZR[dataPosition] = X; dataBZR[dataPosition+1] = X;}
    void pushDSLWL(float X) {dataDSL[dataPosition] = X; dataDSL[dataPosition+1] = X;}
    void pushDSLWR(float X) {dataDSR[dataPosition] = X; dataDSR[dataPosition+1] = X;}
    void pushDRMSL(float X) {dataDRL[dataPosition] = X; dataDRL[dataPosition+1] = X;}
    void pushDRMSR(float X) {dataDRR[dataPosition] = X; dataDRR[dataPosition+1] = X;}
    void pushDZERL(float X) {dataDZL[dataPosition] = X; dataDZL[dataPosition+1] = X;}
    void pushDZERR(float X) {dataDZR[dataPosition] = X; dataDZR[dataPosition+1] = X;}
    void pushIncrement() {
        dataPosition++;
        if (dataPosition >= (unsigned long)fmin(displayWidth,5150)) dataPosition = 0;
    }

    void resetArrays(){
        dataPosition = 0;
        peakBar = 0.0f;
        slewBar = 0.0f;
        bassBar = 0.0f;
        peakBarWidth = 0.0f;
        slewBarWidth = 0.0f;
        bassBarWidth = 0.0f;
        wideFlash = 0.0;
        totalDotWeight = 0.0f;
        highestDotWeight = 1.0f;
        totalPackage = juce::String();
        numberScore = 101.0;
        bonusScore = juce::String();
        directions = juce::String();
        directionsOpacity = 0.0f;
        cumulativePlus = 0.0;
        durationPlus = 32.0;
        blackLine = 0.0;
        scoreNub = 0.0;
        indicateUp = false;
        animateUp = 32.0;
        cumulativeUp = 0.0;
        durationUp = 32.0;
        previousNub = 0.0;
        power = juce::String();
        detail = juce::String();
        authority = juce::String();
        storeR = 1.0f;
        storeG = 1.0f;
        storeB = 1.0f;
        cyanFix = 1.0f;
        outputR = 10.0f;
        outputG = 10.0f;
        outputB = 10.0f;
        outputMin = 0.0f;
        gradientMin = 0.0f;
        outputVol = 0.0f;
        sustainedClip = 180.0f;
        meterPlaying = true;
        backdropColour = juce::Colours::white;
        cachedColour = juce::Colours::white;
        
        for (unsigned long count = 0; count < totalBins; ++count) //count through all the points in the array
        {
            peakTrack[count] = 0.0f;
            slewTrack[count] = 0.0f;
            bassTrack[count] = 0.0f;
        }
        peakTrack[0] = slewTrack[0] = bassTrack[0] = 0.0f;
        for (unsigned long count = 0; count < totalBar; ++count) //count through all the points in the array
        {
            barBins[count] = 1.0f;
        }
        barBins[0] = 1.0;
        for (unsigned long count = 0; count < dataPoints; ++count) //count through all the points in the array
        {
            dataPL[count] = 0.0f;
            dataPR[count] = 0.0f;
            dataSL[count] = 0.0f;
            dataSR[count] = 0.0f;
            dataZL[count] = 0.0f;
            dataZR[count] = 0.0f;
            dataBSL[count] = 0.0f;
            dataBSR[count] = 0.0f;
            dataBRL[count] = 0.0f;
            dataBRR[count] = 0.0f;
            dataBZL[count] = 1000.0f;
            dataBZR[count] = 1000.0f;
            dataDSL[count] = 0.0f;
            dataDSR[count] = 0.0f;
            dataDRL[count] = 0.0f;
            dataDRR[count] = 0.0f;
            dataDZL[count] = 0.0f;
            dataDZR[count] = 0.0f;
            backR[count] = 1.0f;
            backG[count] = 1.0f;
            backB[count] = 1.0f;
            backK[count] = 0.0f;
            backP[count] = 0.0f;
        }
        repaint(); //and update the UI to immediately see the result
    }
};

extern AirwindowsLookAndFeel airwindowsLookAndFeel;
extern AirwindowsMeter meter;

#endif // AIRWINDOWSUI_H
