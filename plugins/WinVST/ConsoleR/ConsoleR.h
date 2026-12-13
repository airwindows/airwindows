/* ========================================
 *  ConsoleR - ConsoleR.h
 *  Created 8/12/11 by SPIAdmin 
 *  Copyright (c) Airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __ConsoleR_H
#define __ConsoleR_H

#ifndef __audioeffect__
#include "audioeffectx.h"
#endif

#include <set>
#include <string>
#include <math.h>

enum {
	kParamMDE,
	kParamSMO,
	kParamHIP,
	kParamMOR,
	kParamRAT,
	kParamATK,
	kParamRLS,
	
	kParamHIG,
	kParamHIF,
	kParamHIQ,
	kParamHMG,
	kParamHMF,
	kParamHMQ,
	kParamLSG,
	kParamLSF,
	kParamLSQ,
	
	kParamPAN,
	kParamFAD,
	kNumParameters
}; //

const int kNumPrograms = 0;
const int kNumInputs = 2;
const int kNumOutputs = 2;
const unsigned long kUniqueId = 'cnrl';    //Change this to what the AU identity is!

class ConsoleR : 
    public AudioEffectX 
{
public:
    ConsoleR(audioMasterCallback audioMaster);
    ~ConsoleR();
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
    
	float MDE;
	float SMO;
	float HIP;
	float MOR;
	float RAT;
	float ATK;
	float RLS;
	
	float HIG;
	float HIF;
	float HIQ;
	float HMG;
	float HMF;
	float HMQ;
	float LSG;
	float LSF;
	float LSQ;
	
	float PAN;
	float FAD;
	
	enum {
		bezierRetroB_A,bezierRetroB_B,bezierRetroB_C,bezierRetroB,
		bezierHigh_A,bezierHigh_B,bezierHigh_C,bezierHigh,
		bezierHmid_A,bezierHmid_B,bezierHmid_C,bezierHmid,
		bezierLow_A,bezierLow_B,bezierLow_C,bezierLow,
		bezierMbpPad_A,bezierMbpPad_B,bezierMbpPad_C,bezierMbpPad,
		bezierHighF_A,bezierHighF_B,bezierHighF_C,bezierHighF,
		bezierMidF_A,bezierMidF_B,bezierMidF_C,bezierMidF,
		bezierLowF_A,bezierLowF_B,bezierLowF_C,bezierLowF,
		bezierHighQ_A,bezierHighQ_B,bezierHighQ_C,bezierHighQ,
		bezierMidQ_A,bezierMidQ_B,bezierMidQ_C,bezierMidQ,
		bezierLowQ_A,bezierLowQ_B,bezierLowQ_C,bezierLowQ,
		bezierThresh_A,bezierThresh_B,bezierThresh_C,bezierThresh,
		bezierRatio_A,bezierRatio_B,bezierRatio_C,bezierRatio,
		bezierMore_A,bezierMore_B,bezierMore_C,bezierMore,
		bezierGainL_A,bezierGainL_B,bezierGainL_C,bezierGainL,
		bezierGainR_A,bezierGainR_B,bezierGainR_C,bezierGainR,
		bezier_cycle,
		bezier_total
	}; //control smoothing as basic use of bezier curves
	double bezier[bezier_total];
	
	double rbSampleL, rbSampleR;
	
	enum {
		bez_A,
		bez_B,
		bez_C,
		bez_Ctrl,
		bez_cycle,
		bez_min,
		bez_comp,
		bez_total
	}; //the new undersampling. bez signifies the bezier curve reconstruction
	double bezComp[bez_total];
	//Dynamics4
	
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
	
	enum {
		bip_drbLA, bip_drbLB, bip_drbLC, bip_drbLD, bip_prbLA, bip_prbLB, bip_prbLC, bip_prbLD,
		bip_drbRA, bip_drbRB, bip_drbRC, bip_drbRD, bip_prbRA, bip_prbRB, bip_prbRC, bip_prbRD,
		bip_dvAA, bip_dvAB, bip_dvAC, bip_dvAD, bip_pvAA, bip_pvAB, bip_pvAC, bip_pvAD,
		bip_dvBA, bip_dvBB, bip_dvBC, bip_dvBD, bip_pvBA, bip_pvBB, bip_pvBC, bip_pvBD,
		bip_dvLA, bip_dvLB, bip_dvLC, bip_dvLD, bip_pvLA, bip_pvLB, bip_pvLC, bip_pvLD,
		bip_dvRA, bip_dvRB, bip_dvRC, bip_dvRD, bip_pvRA, bip_pvRB, bip_pvRC, bip_pvRD,
		bip_total //each distortion section can have one of these, it stacks well
	}; //not remotely elliptic BLEP antialiasing, instead it is derivative BIP :D
	double bip[bip_total];
	double bip_delta;
	
	uint32_t fpdL;
	uint32_t fpdR;
	//default stuff
};

#endif
