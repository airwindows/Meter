// AirwindowsUI by Chris Johnson
// Initial seed code for the meter created by Paul Walker on 8/23/21.
#include "AirwindowsUI.h"
#ifndef M_PI
#  define M_PI (3.14159265358979323846)
#endif
#ifndef M_PI_2
#  define M_PI_2 (1.57079632679489661923)
#endif

void AirwindowsMeter::mouseDown(const juce::MouseEvent &event)
{
    if (event.getNumberOfClicks() > 1) resetArrays();
    else meterPlaying = !meterPlaying;
}

void AirwindowsMeter::paint(juce::Graphics &g)
{
    float vS = displayHeight/600.0f; // short for vScale: everything * this
    if ((sqrt(vS*90.0f)*1.618f) > 9.0f) {
        g.fillAll(juce::Colours::white); //blank screen before doing anything, unless our draw covers the whole display anyway
        g.setColour(juce::Colours::lightgrey);
        g.fillRect(0,  (int)(29.0f*vS), getWidth(),1); // 3.5k markings
        g.fillRect(0,  (int)(58.0f*vS), getWidth(),1); // 1k markings
        g.fillRect(0,  (int)(77.0f*vS), getWidth(),1); // 500 markings
        g.fillRect(0, (int)(103.02*vS), getWidth(),1); // 200 markings
        g.fillRect(0, (int)(130.02f*vS), getWidth(),1);// 100 markings
        g.fillRect(0, (int)(150.2f*vS), getWidth(),1); // 60 markings
        g.fillRect(0, (int)(164.9f*vS), getWidth(),1); // 45 markings
        g.fillRect(0, (int)(175.2f*vS), getWidth(),1); // 35 markings
        
        g.fillRect(0,  (int)(260.0f*vS), getWidth(),1); // -6dB markings
        g.fillRect(0, (int)(301.02*vS), getWidth(),1); //-12dB markings
        g.fillRect(0, (int)(330.02f*vS), getWidth(),1); //-18dB markings
        g.fillRect(0, (int)(350.2f*vS), getWidth(),1); //-24dB markings
        g.fillRect(0, (int)(364.9f*vS), getWidth(),1); //-30dB markings
        g.fillRect(0, (int)(375.2f*vS), getWidth(),1); //-36dB markings
        
        g.fillRect(0,  (int)(460.0f*vS), getWidth(),1);
        g.fillRect(0, (int)(501.02*vS), getWidth(),1);
        g.fillRect(0, (int)(530.02f*vS), getWidth(),1);
        g.fillRect(0, (int)(550.2f*vS), getWidth(),1);
        g.fillRect(0, (int)(564.9f*vS), getWidth(),1);
        g.fillRect(0, (int)(575.2f*vS), getWidth(),1);
    
        g.fillRect(0, (int)(200.0f*vS), getWidth(), 2);
        g.fillRect(0, (int)(400.0f*vS), getWidth(), 2); // meter borders
    } else {
        g.fillAll(backdropColour);
    } //blank screen before doing anything, unless our draw covers the whole display anyway
    
    for (unsigned long count = 0; count < fmin(displayWidth,5150); ++count) //count through all the points in the array
    {
        g.setColour(juce::Colours::black);
        float psDotSizeL = 0.0f;
        float psDotSizeR = 0.0f;
        float slewDotSizeL = 0.0f;
        float slewDotSizeR = 0.0f;
        float bassDotSizeL = 0.0f;
        float bassDotSizeR = 0.0f;
        float peakL = dataPL[count] * 200.0f;
        float peakR = dataPR[count] * 200.0f;
        float slewL = sqrt(dataSL[count])*300.0f;
        float slewR = sqrt(dataSR[count])*300.0f;
        float meterZeroL = (sqrt(dataZL[count])*6.0f)-6.0f;
        if (meterZeroL > 192.0f) meterZeroL = 192.0f;
        float bassL = fmin((sqrt(meterZeroL)*16.18033988749894f)-20.0f,199.0f);
        float meterZeroR = (sqrt(dataZR[count])*6.0f)-6.0f;
        if (meterZeroR > 192.0f) meterZeroR = 192.0f;
        float bassR = fmin((sqrt(meterZeroR)*16.18033988749894f)-20.0f,199.0f);
        float beamZ = (sqrt(fmax(dataBZL[count],dataBZR[count])*0.5f)*6.0f)-6.0f;
        
        float beamZero = fmax((sqrt(beamZ)*20.3f)-20.0f,0.618033988749894f); //this lines up with direct frequency
        float departureZero = fmin(fmax(dataDZL[count],dataDZR[count]) * (float)(1.618f/sqrt(beamZero)),fmax(peakL,peakR)*0.05f);
        
        float beamRMS = sqrt(fmax(dataBRL[count],dataBRR[count]))*205.0f; //this lines up with dB markings
        float departureRMS = sqrt(fabs(fmax(dataDRL[count],dataDRR[count]) * 16.18033988749894f))/(fabs(fmax(dataBRL[count],dataBRR[count]))+0.075f);
        
        float beamSlew = sqrt(fmax(dataBSL[count],dataBSR[count]))*825.0f; //this lines up with lead voc on Helter Skelter hitting the top line
        float departureSlew = (0.001f/fmax(pow(fmax(dataDSL[count],dataDSR[count]),2.0f),0.0001f)) * (float)fmin(fmax(dataPL[count]*dataPL[count]*4.0,dataPR[count]*dataPR[count]*4.0),1.0f);
        //the correction with Peak is to stop literal near-silence from being hyper-high-score for no good reason
        
        //begin draw dots on meters L
        if (peakL > 197.0f) {
            g.setColour(juce::Colour(255, 0, 0));
            g.fillRect((float)count, ((219.0f+(float)sustainedClip)*vS), 1.9f, (181.9f-(float)sustainedClip)*vS);
            sustainedClip *= 0.99f; //peak is clipping!
            if (peakR > 197.0f) sustainedClip *= 0.975f; //if both are clipping, escalate
        } else sustainedClip = 180.0f;
        
        g.setColour(juce::Colour(0, 0, 0));
        g.fillRect((float)count, (float)((beamZero-(departureZero)*0.5f)*vS), 1.0f, departureZero*vS); //draw beamZero
        if (beamRMS > 1.0f) {
            g.fillRect((float)count, (float)((400.0f-(beamRMS+departureRMS))*vS), 1.0f, departureRMS*vS); //draw beamRMS
            g.fillRect((float)count, (float)((400.0f-beamRMS)*vS), 1.0f, 1.618f); //even when very thin
        }
        g.fillRect((float)count, (float)((600.0f-beamSlew)*vS), 1.0f, departureSlew*vS); //draw beamSlew

        psDotSizeL = (dataPL[count]*64.0f) / (fabs((peakL*0.945433426957143f)-slewL)+6.18033988749894f);
        slewDotSizeL = (sin(0.1618f/psDotSizeL)*6.18f)+(sqrt(slewL)*0.1618f);
        bassDotSizeL = sqrt(meterZeroL*0.1f*dataPL[count]);
        if (psDotSizeL > 1.0f) g.setColour(juce::Colour::fromFloatRGBA(fmax((slewL-(peakL*0.945433426957143f)),0.0f)*0.029f,
                                                                       fmax(((peakL*0.945433426957143f)-slewL),0.0f)*0.012f, 1.0f, 1.0f));
        else if (slewL > peakL) g.setColour(juce::Colour::fromFloatRGBA(fmin((64.0f+slewL)/128.0f,1.0f), 0.0f, 0.0f, 1.0f));
        else                    g.setColour(juce::Colour::fromFloatRGBA(0.0f, fmax((160.0f-peakL)/160.0f,0.0f), 0.0f, 1.0f)); //set COLOR
        
        if (peakL > 1.0f) g.fillRect((float)count, (float)((400.0f - peakL)*vS), psDotSizeL+0.618f, (psDotSizeL+0.618f)*vS);
        
        g.fillRect((float)count, (float)((600.0f-slewL)*vS), slewDotSizeL+0.618f, slewDotSizeL*vS); //draw slew
        
        if (bassL < 199.0f-(bassDotSizeL+fmax(pow(peakL/140.0f,4.0f),0.0f))) g.fillRect((float)count, bassL*vS, bassDotSizeL+fmax(pow(peakL/140.0f,4.0f),0.0f), (bassDotSizeL+fmax(pow(peakL/140.0f,4.0f),0.0f))*vS); //zero cross subs
        //end draw dots on meters L
        //begin draw dots on meters R
        if (peakR > 197.0f) {
            g.setColour(juce::Colour(255, 0, 0));
            g.fillRect((float)count, ((219.0f+(float)sustainedClip)*vS), 1.9f, (181.9f-(float)sustainedClip)*vS);
            sustainedClip *= 0.99f; //peak is clipping!
            if (peakL > 197.0f) sustainedClip *= 0.975f; //if both are clipping, escalate
        } else sustainedClip = 180.0f;
        
        psDotSizeR = (dataPR[count]*64.0f) / (fabs((peakR*0.945433426957143f)-slewR)+6.18033988749894f);
        slewDotSizeR = (sin(0.1618f/psDotSizeR)*6.18f)+(sqrt(slewR)*0.1618f);
        bassDotSizeR = sqrt(meterZeroR*0.1f*dataPR[count]);
        if (count < dataPosition && count > dataPosition-2) {
            backR[count] = (float)storeR;
            backG[count] = (float)storeG;
            backB[count] = (float)storeB; //RGB backdrop for text
        }
        if (psDotSizeR > 1.0f) g.setColour(juce::Colour::fromFloatRGBA(fmax((slewR-(peakR*0.945433426957143f)),0.0f)*0.029f,
                                                                       fmax(((peakR*0.945433426957143f)-slewR),0.0f)*0.012f, 1.0f, 1.0f));
        else if (slewR > peakR) g.setColour(juce::Colour::fromFloatRGBA(fmin((64.0f+slewR)/128.0f,1.0f), 0.0f, 0.0f, 1.0f));
        else                    g.setColour(juce::Colour::fromFloatRGBA(0.0f, fmax((160.0f-peakR)/160.0f,0.0f), 0.0f, 1.0f)); //set COLOR
        
        if (peakR > 1.0f) g.fillRect((float)count, (float)((400.0f - peakR)*vS), psDotSizeR+0.618f, (psDotSizeR+0.618f)*vS);
        
        g.fillRect((float)count, (float)((600.0f-slewR)*vS), slewDotSizeR+0.618f, slewDotSizeR*vS); //draw slew
        
        if (bassR < 199.0f-(bassDotSizeR+fmax(pow(peakR/140.0f,4.0f),0.0f))) g.fillRect((float)count, bassR*vS, bassDotSizeR+fmax(pow(peakR/140.0f,4.0f),0.0f), (bassDotSizeR+fmax(pow(peakL/140.0f,4.0f),0.0f))*vS); //zero cross subs
        //end draw dots on meters R
        
        g.setColour(juce::Colour::fromFloatRGBA(backR[count], backG[count], backB[count], 1.0f));
        g.fillRect((float)(count)-0.25f, 0.0f, 1.5f, 19.5f*vS); //top bar
        
        g.setColour(juce::Colours::black); g.setOpacity(backK[count]);
        g.fillRect((float)(count)-0.25f, (backP[count]-backK[count])*vS, 1.5f, (1.0f+backK[count])*vS); //dots
        barBins[(unsigned long)fmax(fmin(backP[count],20.0),0.0)] += backK[count]; //add value of dot to array
        
        unsigned long bintracker;
        bintracker = (unsigned long)((peakL-((180.0f-sustainedClip)*1.618033988749894f)) * (0.005f*(float)totalBins));
        //converts 0-200 to 0-bin number for textscore bins, and the peak measurement will also try to incorporate varying clip lengths
        //on the grounds that FOR loudenated stuff, variety in the length of total clip registers for our purposes.
        bintracker = (unsigned long)(totalBins - (fabs((int)bintracker-(int)totalBins))); //mirror around max value so it reflects
        if (bintracker > 0 && bintracker <= totalBins) peakTrack[bintracker] += psDotSizeL;
        bintracker = (unsigned long)((peakR-((180.0f-sustainedClip)*1.618033988749894f)) * (0.005f*(float)totalBins));
        bintracker = (unsigned long)(totalBins - (fabs((int)bintracker-(int)totalBins)));
        if (bintracker > 0 && bintracker <= totalBins) peakTrack[bintracker] += psDotSizeR;
        //peak textscore bins
        bintracker = (unsigned long)(slewL * (0.005f*(float)totalBins));//converts 0-200 to 0-bin number for textscore bins
        bintracker = (unsigned long)(totalBins - (fabs((int)bintracker-(int)totalBins))); //mirror around max value so it reflects
        if (bintracker > 0 && bintracker <= totalBins) slewTrack[bintracker] += slewDotSizeL;
        bintracker = (unsigned long)(slewR * (0.005f*(float)totalBins));
        bintracker = (unsigned long)(totalBins - (fabs((int)bintracker-(int)totalBins)));
        if (bintracker > 0 && bintracker <= totalBins) slewTrack[bintracker] += slewDotSizeR;
        //slew textscore bins
        bintracker = (unsigned long)(bassL * (0.005f*(float)totalBins));//converts 0-200 to 0-bin number for textscore bins
        bintracker = (unsigned long)(totalBins - (fabs((int)bintracker-(int)totalBins))); //mirror around max value so it reflects
        if (bintracker > 0 && bintracker <= totalBins) bassTrack[bintracker] += bassDotSizeL;
        bintracker = (unsigned long)(bassR * (0.005f*(float)totalBins));
        bintracker = (unsigned long)(totalBins - (fabs((int)bintracker-(int)totalBins)));
        if (bintracker > 0 && bintracker <= totalBins) bassTrack[bintracker] += bassDotSizeR;
        //bass textscore bins
        
        //bins are for reinforcing score of a dispersed cloud of dot positions rather than maxing out a position
        float peakScore = 0.0;
        float slewScore = 0.0;
        float bassScore = 0.0;
        float sinScale = 0.0;
        for (unsigned long binscale = 0; binscale < totalBins; ++binscale) {
            peakTrack[binscale] = fmax(fmin(peakTrack[binscale]-0.1618033988749894f, 1.618033988749894f),0.0f); //decrement speed
            sinScale = fmax(sin(((float)binscale/(float)totalBins)*(float)M_PI_2),0.0f);
            //sin(1.57) weighting means big red dots in good places, ignore green slews at bottom
            peakScore += (float)sin(peakTrack[binscale]) * sinScale;
            
            slewTrack[binscale] = fmax(fmin(slewTrack[binscale]-0.1618033988749894f, 1.618033988749894f),0.0f); //decrement speed
            slewScore += (float)sin(slewTrack[binscale]) * sinScale;
            
            bassTrack[binscale] = fmax(fmin(bassTrack[binscale]-0.1618033988749894f, 1.618033988749894f),0.0f); //decrement speed
            sinScale = fmax(sin(((float)binscale/(float)totalBins)*(float)M_PI),0.0f);
            //sin(3.1415) does a sine weighting on zero cross meter, but resists overweighting midrange sections
            bassScore += (float)sin(bassTrack[binscale]) * sinScale;
        }
        
        if (count == (unsigned long)dataPosition-1) { //only update score display more infrequently
            outputVol = (sqrt(fmax(dataPL[count],dataPR[count]))+outputVol)*0.5;
            outputB += peakScore*1.268f;
            outputR += slewScore*(1.85-outputVol);
            outputG += bassScore*1.0879f;
            //our volume measurement gets kicked up towards 0 by peak or slew
            peakBar = pow(peakScore, 1.618033988749894f)*1.268f;
            slewBar = pow(slewScore, 1.618033988749894f)*(float)(1.85-outputVol);
            bassBar = pow(bassScore, 1.618033988749894f)*1.0879f;
            peakBarWidth = departureRMS;
            slewBarWidth = departureSlew;
            bassBarWidth = departureZero;
            durationPlus += (outputVol*0.5)+0.5; //helps stop punishing fades with score collapse
            blackLine = sqrt(departureZero * departureRMS * departureSlew)*0.3f; //this produces the basis for our number score
            
            double diffA = fabs(peakBar - slewBar)+1.0;
            double diffB = fabs(bassBar - slewBar)+1.0;
            double diffC = fabs(peakBar - bassBar)+1.0;
            double cumulativeAmount = sqrt(diffA*diffB*diffC);
            
            wideFlash = (5000.0f*outputVol)/cumulativeAmount;
            cumulativePlus += blackLine/cumulativeAmount;
            
            backK[count] = (float)pow((blackLine*0.618033988749894)/cumulativeAmount,1.618033988749894); //opacity of dot on color bar
            backP[count] = 19.0f-((peakBar+slewBar+bassBar)*0.3333f); //rough positioning of dot on color bar
            
            barBins[(unsigned long)fmax(fmin(backP[count],20.0),0.0)] += backK[count]; //add value of dot to array
            totalDotWeight = 0.0f;
            highestDotWeight = 1.0f;
            for (unsigned long trackDots = 1; trackDots < totalBar; trackDots++) //count through all the points in the array
            {
                totalDotWeight += barBins[trackDots];
                if (barBins[trackDots] > highestDotWeight) highestDotWeight = barBins[trackDots];
            }
            double outputDivisor = totalDotWeight / highestDotWeight;
            
            //bigger is better for cumulative/duration, we divide by what we get here to get a high score number like #1 or low like #999
            if (cumulativePlus/durationPlus < scoreNub) scoreNub = cumulativePlus/durationPlus; //take drops immediately
            else scoreNub += fmin(cumulativePlus/durationPlus-scoreNub,outputVol*outputVol*0.00618033988749894); //slew restrict increases moderately
            //the slew restrict limits how fast the energy rise metric can go DOWN: it's mostly about builds, not fades
            
            indicateUp = false; durationUp += (outputVol*0.5)+0.5; //also helps not punish fades with score collapse
            if (scoreNub >= previousNub) {cumulativeUp += 1.0; indicateUp = true;}
            previousNub = scoreNub;
            //this is the ongoing 'how consistently is the energy rising' metric
            
            numberScore = (6.18033988749894/pow( pow(cumulativePlus/durationPlus,1.618033988749894)*pow(cumulativeUp/durationUp,1.618033988749894) ,1.618033988749894)) /outputDivisor;
            //this is our big score maker, that incorporates 'slow build' quality and 'dot weight maximizing'
            //slow build means Meter likes it if the score is increasing as in Stairway to Heaven and many more
            //dot weight maximizing means if the hot moments are happening at all energy levels that's good
            if (numberScore < 1.45) numberScore = 1.45; //top position of nub should not overlap: (int) 1.45 is still 1
            if (numberScore < 1000.0) bonusScore = juce::String((int)numberScore);
            else bonusScore = juce::String(" ");
            
        }
    }
    
    float cursorWidth = fmin(totalDotWeight/highestDotWeight,sqrt(47.8f*vS));
    //vS is vertical scaling, but we're using it here to make the maximum cursor shape a perfect 2.39/1 like a tiny Cinerama for 'ultrawide scope'
    g.setColour(juce::Colours::white); g.setOpacity(0.618f);
    g.fillRect((float)dataPosition-(cursorWidth*cursorWidth*0.5f), 0.0f, cursorWidth*cursorWidth, 20.0f*vS); //fill the tiny cursor bar with white
    g.fillRect((float)dataPosition-(cursorWidth*cursorWidth*0.5f), 1.0f, (cursorWidth*cursorWidth)-1.0f, 0.618f*vS); //top edge highlight
    g.fillRect((float)dataPosition-((cursorWidth*cursorWidth*0.5f)-1.0f), 0.0f, 1.618f, 19.0f*vS); //left edge highlight
    for (unsigned long trackDots = 1; trackDots < totalBar; trackDots++) //count through all the points in the array
    {
        float dotWeight = sin(barBins[trackDots]/highestDotWeight);
        g.setColour(juce::Colour::fromFloatRGBA(0.0f, 0.0f, 0.0f, dotWeight));
        g.fillRect((float)dataPosition-(cursorWidth*cursorWidth*0.5f), trackDots*vS, cursorWidth*cursorWidth, 1.0f*vS); //draw the dot weights as white-to-black tiny cursor bar
    }
    g.setColour(juce::Colours::black);
    g.drawRect((float)dataPosition-(cursorWidth*cursorWidth*0.5f), 0.0f, cursorWidth*cursorWidth, 21.0f*vS, 1.0f); //outline the tiny cursor bar
    //draw the color-bar cursor under the score number so the number can always be read

    float scaleFont = (sqrt(vS*92.0f)*1.618f);
    if (scaleFont > 9.0f) { //this is full size and can draw all the text
        g.setFont(scaleFont*1.618f);
        g.setOpacity(0.618f);
        g.setColour(juce::Colours::white);
        g.drawText(bonusScore, 1, 1, displayWidth, (int)(20.0f*vS), juce::Justification::centred);
        //underdrawing in white for areas prone to get covered up with dots
        g.setOpacity(1.0f);
        g.setColour(juce::Colours::black);
        g.drawText(bonusScore, 0, 0, displayWidth, (int)(20.0f*vS), juce::Justification::centred);
        g.setOpacity(1.0f);
        g.setFont(scaleFont);
        int drawText = (int)(scaleFont * 0.618f);
        if (storeG < storeR && storeG < storeB) g.drawText("zero cross +", drawText, (int)(23.0f*vS), displayWidth, drawText, juce::Justification::topLeft);
        else {
            if (storeG > storeR && storeG > storeB) g.drawText("zero cross -", drawText, (int)(23.0f*vS), displayWidth, drawText, juce::Justification::topLeft);
            else g.drawText("zero cross", drawText, (int)(23.0f*vS), displayWidth, drawText, juce::Justification::topLeft);
        }
        if (storeB < storeR && storeB < storeG) g.drawText("peak +", drawText, (int)(203*vS), displayWidth, drawText, juce::Justification::topLeft);
        else {
            if (storeB > storeR && storeB > storeG) g.drawText("peak -", drawText, (int)(203*vS), displayWidth, drawText, juce::Justification::topLeft);
            else g.drawText("peak", drawText, (int)(203*vS), displayWidth, drawText, juce::Justification::topLeft);
        }
        if (storeR < storeG && storeR < storeB) g.drawText("slew +", drawText, (int)(403*vS), displayWidth, drawText, juce::Justification::topLeft);
        else {
            if (storeR > storeG && storeR > storeB) g.drawText("slew -", drawText, (int)(403*vS), displayWidth, drawText, juce::Justification::topLeft);
            else g.drawText("slew", drawText, (int)(403*vS), displayWidth, drawText, juce::Justification::topLeft);
        }
        g.drawText("1 kHz", drawText, (int)(58.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("500 Hz", drawText, (int)(77.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("200 Hz", drawText, (int)(103.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("100 Hz", drawText, (int)(130.02f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("60 Hz", drawText, (int)(150.2f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("45 Hz", drawText, (int)(164.9f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("35 Hz", drawText, (int)(175.2f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("-6 dB", drawText, (int)(260.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("-12 dB", drawText, (int)(301.02f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("-18 dB", drawText, (int)(330.02f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("-24 dB", drawText, (int)(350.2f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("-30 dB", drawText, (int)(364.9f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("-36 dB", drawText, (int)(375.2f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("exciting", drawText, (int)(455.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("present", drawText, (int)(496.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.drawText("absent", drawText, (int)(525.0f*vS)-7, displayWidth, drawText, juce::Justification::bottomLeft);
        g.setColour(juce::Colours::darkgrey);
        g.setOpacity(1.0f);
        g.fillRect(0, (int)(21.0f*vS), getWidth(), 2); // outline backdrop color line
    } else { //this is much smaller and needs to draw just the basics and the score bigger
        g.setColour(juce::Colours::darkgrey);
        g.setOpacity(0.9f);
        g.fillRect(0, (int)(20.0f*vS), getWidth(), 1); // outline backdrop color line

        g.setFont(displayHeight*1.125f); //larger font for the tiny window, and the style seen in ConsoleX3
        g.setOpacity(0.21f);
        g.setColour(juce::Colours::white);
        g.drawText(bonusScore, 0, 1, displayWidth, displayHeight+1, juce::Justification::centred, false);
        g.drawText(bonusScore, 1, 0, displayWidth+1, displayHeight, juce::Justification::centred, false);
        g.setOpacity(0.51f);
        g.setColour(juce::Colours::white);
        g.drawText(bonusScore, 1, 1, displayWidth+1, displayHeight+1, juce::Justification::centred, false);
        g.setOpacity(1.0f);
        g.setColour(juce::Colours::black);
        g.drawText(bonusScore, 0, 0, displayWidth, displayHeight, juce::Justification::centred, false);
    }
    
    if (peakBar > 16.0f) peakBar = 16.0f; //these are the points the score hits what is considered optimum
    if (slewBar > 19.0f) slewBar = 19.0f; //the numbers for line height/position below
    if (bassBar > 15.0f) bassBar = 15.0f; //are 179 and 199 divided by this, so the bars are bounded by the meters
    peakBar *= 12.4375f;
    slewBar *= 10.473684f;
    bassBar *= 11.933333f;
    float flashSquare = (peakBar+slewBar+bassBar)*0.3333333f; //we can have the flash always be at the position of the balance
    float matchOpacity = (float)wideFlash*0.0005f;
    int balanceWidth = (int)(sqrt(wideFlash));
    float lineWeight = sqrt(vS)*1.618f;
    g.setColour(juce::Colour(0, 255, 10)); g.setOpacity(matchOpacity);
    g.fillEllipse((float)((int)dataPosition-balanceWidth), ((200.0f-flashSquare)*vS)-balanceWidth, balanceWidth*2.0f, balanceWidth*2.0f);
    g.setColour(juce::Colour(0, 200, 0)); g.setOpacity(matchOpacity);
    g.drawEllipse((float)((int)dataPosition-balanceWidth), ((200.0f-flashSquare)*vS)-balanceWidth, balanceWidth*2.0f, balanceWidth*2.0f,lineWeight);
    g.setOpacity(1.0f);
    g.fillRect((int)dataPosition-(int)bassBarWidth, (int)((200.0f-bassBar)*vS), (int)(bassBarWidth*2.0), (int)(bassBar*vS));

    g.setColour(juce::Colour(10, 90, 255)); g.setOpacity(matchOpacity);
    g.fillEllipse((float)((int)dataPosition-balanceWidth), ((400.0f-flashSquare)*vS)-balanceWidth, balanceWidth*2.0f, balanceWidth*2.0f);
    g.setColour(juce::Colour(0, 20, 200)); g.setOpacity(matchOpacity);
    g.drawEllipse((float)((int)dataPosition-balanceWidth), ((400.0f-flashSquare)*vS)-balanceWidth, balanceWidth*2.0f, balanceWidth*2.0f,lineWeight);
    g.setOpacity(1.0f);
    g.fillRect((int)dataPosition-(int)peakBarWidth, (int)((400.0f-peakBar)*vS), (int)(peakBarWidth*2.0), (int)(peakBar*vS));

    g.setColour(juce::Colour(255, 10, 0)); g.setOpacity(matchOpacity);
    g.fillEllipse((float)((int)dataPosition-balanceWidth), ((600.0f-flashSquare)*vS)-balanceWidth, balanceWidth*2.0f, balanceWidth*2.0f);
    g.setColour(juce::Colour(180, 0, 0)); g.setOpacity(matchOpacity);
    g.drawEllipse((float)((int)dataPosition-balanceWidth), ((600.0f-flashSquare)*vS)-balanceWidth, balanceWidth*2.0f, balanceWidth*2.0f,lineWeight);
    g.setOpacity(1.0f);
    g.fillRect((int)dataPosition-(int)slewBarWidth, (int)((600.0f-slewBar)*vS), (int)(slewBarWidth*2.0), (int)(slewBar*vS));
    
    float scoreFactor = (float)pow(pow(cumulativePlus/durationPlus,1.618033988749894)*pow(cumulativeUp/durationUp,1.618033988749894),1.618033988749894);
    float scaleNub = (float)sqrt(vS*animateUp*(cumulativePlus/durationPlus));
    g.setColour(backdropColour.interpolatedWith(juce::Colour::fromFloatRGBA(scoreFactor, scoreFactor, scoreFactor, 1.0f), scoreFactor));
    g.fillEllipse((float)dataPosition-scaleNub, (float)(getHeight()*numberScore*0.025f), scaleNub*2.0f, scaleNub*2.0f);
    if (indicateUp) {
        float insetWhite = 0.86f;
        animateUp = (64.0f+animateUp)*0.618f;
        g.setColour(juce::Colours::white);
        g.drawEllipse((float)dataPosition-(scaleNub*insetWhite), (float)(getHeight()*numberScore*0.025f)+(scaleNub*(1.0f-insetWhite)), scaleNub*2.0f*insetWhite, scaleNub*2.0f*insetWhite, lineWeight);
    } else animateUp = fmax(1.618f,animateUp-1.618f);
    g.setColour(juce::Colours::black);
    g.drawEllipse((float)dataPosition-scaleNub, (float)(getHeight()*numberScore*0.025f), scaleNub*2.0f, scaleNub*2.0f, lineWeight);
   
    g.setColour (findColour(juce::ResizableWindow::backgroundColourId).interpolatedWith (juce::Colours::black, 0.25f));
    g.fillRect(0, 0, getWidth(), 2);
    g.fillRect(0, 0, 2, getHeight());
    
    g.setColour (findColour(juce::ResizableWindow::backgroundColourId).interpolatedWith (juce::Colours::black, 0.25f));
    g.fillRect(2, getHeight()-2, getWidth(), 2);
    g.fillRect(getWidth()-2, 2, 2, getHeight()-2);
}
