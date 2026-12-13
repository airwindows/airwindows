/*
*	File:		ConsoleR.h
*	
*	Version:	1.0
* 
*	Created:	10/20/26
*	
*	Copyright:  Copyright © 2026 Airwindows, Airwindows uses the MIT license
* 
*	Disclaimer:	IMPORTANT:  This Apple software is supplied to you by Apple Computer, Inc. ("Apple") in 
*				consideration of your agreement to the following terms, and your use, installation, modification 
*				or redistribution of this Apple software constitutes acceptance of these terms.  If you do 
*				not agree with these terms, please do not use, install, modify or redistribute this Apple 
*				software.
*
*				In consideration of your agreement to abide by the following terms, and subject to these terms, 
*				Apple grants you a personal, non-exclusive license, under Apple's copyrights in this 
*				original Apple software (the "Apple Software"), to use, reproduce, modify and redistribute the 
*				Apple Software, with or without modifications, in source and/or binary forms; provided that if you 
*				redistribute the Apple Software in its entirety and without modifications, you must retain this 
*				notice and the following text and disclaimers in all such redistributions of the Apple Software. 
*				Neither the name, trademarks, service marks or logos of Apple Computer, Inc. may be used to 
*				endorse or promote products derived from the Apple Software without specific prior written 
*				permission from Apple.  Except as expressly stated in this notice, no other rights or 
*				licenses, express or implied, are granted by Apple herein, including but not limited to any 
*				patent rights that may be infringed by your derivative works or by other works in which the 
*				Apple Software may be incorporated.
*
*				The Apple Software is provided by Apple on an "AS IS" basis.  APPLE MAKES NO WARRANTIES, EXPRESS OR 
*				IMPLIED, INCLUDING WITHOUT LIMITATION THE IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY 
*				AND FITNESS FOR A PARTICULAR PURPOSE, REGARDING THE APPLE SOFTWARE OR ITS USE AND OPERATION ALONE 
*				OR IN COMBINATION WITH YOUR PRODUCTS.
*
*				IN NO EVENT SHALL APPLE BE LIABLE FOR ANY SPECIAL, INDIRECT, INCIDENTAL OR CONSEQUENTIAL 
*				DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS 
*				OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) ARISING IN ANY WAY OUT OF THE USE, 
*				REPRODUCTION, MODIFICATION AND/OR DISTRIBUTION OF THE APPLE SOFTWARE, HOWEVER CAUSED AND WHETHER 
*				UNDER THEORY OF CONTRACT, TORT (INCLUDING NEGLIGENCE), STRICT LIABILITY OR OTHERWISE, EVEN 
*				IF APPLE HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*
*/
#include "AUEffectBase.h"
#include "ConsoleRVersion.h"

#if AU_DEBUG_DISPATCHER
	#include "AUDebugDispatcher.h"
#endif


#ifndef __ConsoleR_h__
#define __ConsoleR_h__


#pragma mark ____ConsoleR Parameters

// parameters

static const float kDefaultValue_ParamMDE = 0.0;
static const float kDefaultValue_ParamSMO = 0.5;
static const float kDefaultValue_ParamHIP = 0.0;
static const float kDefaultValue_ParamMOR = 0.1;
static const float kDefaultValue_ParamRAT = 0.0;
static const float kDefaultValue_ParamATK = 0.382;
static const float kDefaultValue_ParamRLS = 0.618;

static const float kDefaultValue_ParamHIG = 0.0;
static const float kDefaultValue_ParamHIF = 0.5;
static const float kDefaultValue_ParamHIQ = 0.5;
static const float kDefaultValue_ParamHMG = 0.0;
static const float kDefaultValue_ParamHMF = 0.5;
static const float kDefaultValue_ParamHMQ = 0.5;
static const float kDefaultValue_ParamLSG = 0.0;
static const float kDefaultValue_ParamLSF = 0.5;
static const float kDefaultValue_ParamLSQ = 0.5;

static const float kDefaultValue_ParamPAN = 0.5;
static const float kDefaultValue_ParamFAD = 1.0;



static CFStringRef kParameterMDEName = CFSTR("Cha/Bus");
static CFStringRef kParameterSMOName = CFSTR("Smooth");
static CFStringRef kParameterHIPName = CFSTR("Highpas");
static CFStringRef kParameterMORName = CFSTR("Drive");
static CFStringRef kParameterRATName = CFSTR("Comp");
static CFStringRef kParameterATKName = CFSTR("Attack");
static CFStringRef kParameterRLSName = CFSTR("Release");

static CFStringRef kParameterHIGName = CFSTR("High");
static CFStringRef kParameterHIFName = CFSTR("HighF");
static CFStringRef kParameterHIQName = CFSTR("HighQ");
static CFStringRef kParameterHMGName = CFSTR("Mid");
static CFStringRef kParameterHMFName = CFSTR("MidF");
static CFStringRef kParameterHMQName = CFSTR("MidQ");
static CFStringRef kParameterLSGName = CFSTR("Low");
static CFStringRef kParameterLSFName = CFSTR("LowF");
static CFStringRef kParameterLSQName = CFSTR("LowQ");

static CFStringRef kParameterPANName = CFSTR("Pan");
static CFStringRef kParameterFADName = CFSTR("Fader");

enum {
	kParam_MDE =0,
	kParam_SMO =1,
	kParam_HIP =2,
	kParam_MOR =3,
	kParam_RAT =4,
	kParam_ATK =5,
	kParam_RLS =6,
	
	kParam_HIG =7,
	kParam_HIF =8,
	kParam_HIQ =9,
	kParam_HMG =10,
	kParam_HMF =11,
	kParam_HMQ =12,
	kParam_LSG =13,
	kParam_LSF =14,
	kParam_LSQ =15,
		
	kParam_PAN =16,
	kParam_FAD =17,
	//Add your parameters here...
	kNumberOfParameters=18
};


#pragma mark ____ConsoleR
class ConsoleR : public AUEffectBase
{
public:
	ConsoleR(AudioUnit component);
#if AU_DEBUG_DISPATCHER
	virtual ~ConsoleR () { delete mDebugDispatcher; }
#endif
	
	virtual ComponentResult Reset(AudioUnitScope inScope, AudioUnitElement inElement);

	virtual OSStatus ProcessBufferLists(AudioUnitRenderActionFlags & ioActionFlags, 
						const AudioBufferList & inBuffer, AudioBufferList & outBuffer, 
						UInt32 inFramesToProcess);
	virtual UInt32 SupportedNumChannels(const AUChannelInfo ** outInfo);

	virtual	ComponentResult		GetParameterValueStrings(AudioUnitScope			inScope,
														 AudioUnitParameterID		inParameterID,
														 CFArrayRef *			outStrings);
    
	virtual	ComponentResult		GetParameterInfo(AudioUnitScope			inScope,
												 AudioUnitParameterID	inParameterID,
												 AudioUnitParameterInfo	&outParameterInfo);
    
	virtual ComponentResult		GetPropertyInfo(AudioUnitPropertyID		inID,
												AudioUnitScope			inScope,
												AudioUnitElement		inElement,
												UInt32 &			outDataSize,
												Boolean	&			outWritable );
	
	virtual ComponentResult		GetProperty(AudioUnitPropertyID inID,
											AudioUnitScope 		inScope,
											AudioUnitElement 		inElement,
											void *			outData);

	virtual ComponentResult    Initialize();
	virtual bool				SupportsTail () { return true; }
    virtual Float64				GetTailTime() {return (1.0/GetSampleRate())*0.0;} //in SECONDS! gsr * a number = in samples
    virtual Float64				GetLatency() {return (1.0/GetSampleRate())*0.0;}	// in SECONDS! gsr * a number = in samples
	
	/*! @method Version */
	virtual ComponentResult		Version() { return kConsoleRVersion; }
	
	private: 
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
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


#endif