/* ========================================
 *  MidBump - MidBump.h
 *  Created 8/12/11 by SPIAdmin 
 *  Copyright (c) Airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __MidBump_H
#define __MidBump_H

#ifndef __audioeffect__
#include "audioeffectx.h"
#endif

#include <set>
#include <string>
#include <math.h>

enum {
	kParamHIG,
	kParamHIF,
	kParamHIQ,
	kParamHMG,
	kParamHMF,
	kParamHMQ,
	kParamLSG,
	kParamLSF,
	kParamLSQ,
	
	kNumParameters
}; //

const int kNumPrograms = 0;
const int kNumInputs = 2;
const int kNumOutputs = 2;
const unsigned long kUniqueId = 'midb';    //Change this to what the AU identity is!

class MidBump : 
    public AudioEffectX 
{
public:
    MidBump(audioMasterCallback audioMaster);
    ~MidBump();
    virtual bool getEffectName(char* name);                       // The plug-in name
    virtual VstPlugCategory getPlugCategory();                    // The general category for the plug-in
    virtual bool getProductString(char* text);                    // This is a unique plug-in string provided by Steinberg
    virtual bool getVendorString(char* text);                     // Vendor info
    virtual VstInt32 getVendorVersion();                          // Version number
    virtual void processReplacing (float** inputs, float** outputs, VstInt32 sampleFrames);
    virtual void processDoubleReplacing (double** inputs, double** outputs, VstInt32 sampleFrames);
    virtual void getProgramName(char *name);                      // read the name from the host
    virtual void setProgramName(char *name);                      // changes the name of the preset displayed in the host
	virtual VstInt32 getChunk (void** data, bool isPreset);
	virtual VstInt32 setChunk (void* data, VstInt32 byteSize, bool isPreset);
    virtual float getParameter(VstInt32 index);                   // get the parameter value at the specified index
    virtual void setParameter(VstInt32 index, float value);       // set the parameter at index to value
    virtual void getParameterLabel(VstInt32 index, char *text);  // label for the parameter (eg dB)
    virtual void getParameterName(VstInt32 index, char *text);    // name of the parameter
    virtual void getParameterDisplay(VstInt32 index, char *text); // text description of the current value    
    virtual VstInt32 canDo(char *text);
private:
    char _programName[kVstMaxProgNameLen + 1];
    std::set< std::string > _canDo;
    
	float HIG;
	float HIF;
	float HIQ;
	float HMG;
	float HMF;
	float HMQ;
	float LSG;
	float LSF;
	float LSQ;
	
	enum {
		mbp_highNL, mbp_highOL, mbp_highAL, mbp_highBL, mbp_highCL, mbp_highLastL, 
		mbp_midNL, mbp_midOL, mbp_midAL, mbp_midBL, mbp_midCL, mbp_midDL,
		mbp_lowNL, mbp_lowOL, mbp_lowAL, mbp_lowBL, mbp_lowCL, mbp_lowDL, mbp_lowEL,
		mbp_highNR, mbp_highOR, mbp_highAR, mbp_highBR, mbp_highCR, mbp_highLastR, 
		mbp_midNR, mbp_midOR, mbp_midAR, mbp_midBR, mbp_midCR, mbp_midDR,
		mbp_lowNR, mbp_lowOR, mbp_lowAR, mbp_lowBR, mbp_lowCR, mbp_lowDR, mbp_lowER,
		mbp_total
	};
	double mbp[mbp_total];	
	
	uint32_t fpdL;
	uint32_t fpdR;
	//default stuff
};

#endif
