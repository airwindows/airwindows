/*
*	File:		MidBump.cpp
*	
*	Version:	1.0
* 
*	Created:	9/14/26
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
/*=============================================================================
	MidBump.cpp
	
=============================================================================*/
#include "MidBump.h"


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

AUDIOCOMPONENT_ENTRY(AUBaseFactory, MidBump)


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::MidBump
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
MidBump::MidBump(AudioUnit component)
	: AUEffectBase(component)
{
	CreateElements();
	Globals()->UseIndexedParameters(kNumberOfParameters);
	SetParameter(kParam_HIG, kDefaultValue_ParamHIG );
	SetParameter(kParam_HIF, kDefaultValue_ParamHIF );
	SetParameter(kParam_HIQ, kDefaultValue_ParamHIQ );
	SetParameter(kParam_HMG, kDefaultValue_ParamHMG );
	SetParameter(kParam_HMF, kDefaultValue_ParamHMF );
	SetParameter(kParam_HMQ, kDefaultValue_ParamHMQ );
	SetParameter(kParam_LSG, kDefaultValue_ParamLSG );
	SetParameter(kParam_LSF, kDefaultValue_ParamLSF );
	SetParameter(kParam_LSQ, kDefaultValue_ParamLSQ );
	
#if AU_DEBUG_DISPATCHER
	mDebugDispatcher = new AUDebugDispatcher (this);
#endif
	
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::GetParameterValueStrings
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ComponentResult			MidBump::GetParameterValueStrings(AudioUnitScope		inScope,
                                                                AudioUnitParameterID	inParameterID,
                                                                CFArrayRef *		outStrings)
{
        
    return kAudioUnitErr_InvalidProperty;
}



//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::GetParameterInfo
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ComponentResult			MidBump::GetParameterInfo(AudioUnitScope		inScope,
                                                        AudioUnitParameterID	inParameterID,
                                                        AudioUnitParameterInfo	&outParameterInfo )
{
	ComponentResult result = noErr;

	outParameterInfo.flags = 	kAudioUnitParameterFlag_IsWritable
						|		kAudioUnitParameterFlag_IsReadable;
    
    if (inScope == kAudioUnitScope_Global) {
        switch(inParameterID)
        {
            case kParam_HIG:
                AUBase::FillInParameterName (outParameterInfo, kParameterHIGName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamHIG;
                break;
            case kParam_HIF:
                AUBase::FillInParameterName (outParameterInfo, kParameterHIFName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamHIF;
                break;
            case kParam_HIQ:
                AUBase::FillInParameterName (outParameterInfo, kParameterHIQName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamHIQ;
                break;
            case kParam_HMG:
                AUBase::FillInParameterName (outParameterInfo, kParameterHMGName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamHMG;
                break;
            case kParam_HMF:
                AUBase::FillInParameterName (outParameterInfo, kParameterHMFName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamHMF;
                break;
            case kParam_HMQ:
                AUBase::FillInParameterName (outParameterInfo, kParameterHMQName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamHMQ;
                break;
            case kParam_LSG:
                AUBase::FillInParameterName (outParameterInfo, kParameterLSGName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamLSG;
                break;
            case kParam_LSF:
                AUBase::FillInParameterName (outParameterInfo, kParameterLSFName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamLSF;
                break;
            case kParam_LSQ:
                AUBase::FillInParameterName (outParameterInfo, kParameterLSQName, false);
                outParameterInfo.unit = kAudioUnitParameterUnit_Generic;
                outParameterInfo.minValue = 0.0;
                outParameterInfo.maxValue = 1.0;
                outParameterInfo.defaultValue = kDefaultValue_ParamLSQ;
                break;
			default:
                result = kAudioUnitErr_InvalidParameter;
                break;
            }
	} else {
        result = kAudioUnitErr_InvalidParameter;
    }
    


	return result;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::GetPropertyInfo
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ComponentResult			MidBump::GetPropertyInfo (AudioUnitPropertyID	inID,
                                                        AudioUnitScope		inScope,
                                                        AudioUnitElement	inElement,
                                                        UInt32 &		outDataSize,
                                                        Boolean &		outWritable)
{
	return AUEffectBase::GetPropertyInfo (inID, inScope, inElement, outDataSize, outWritable);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::GetProperty
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ComponentResult			MidBump::GetProperty(	AudioUnitPropertyID inID,
                                                        AudioUnitScope 		inScope,
                                                        AudioUnitElement 	inElement,
                                                        void *			outData )
{
	return AUEffectBase::GetProperty (inID, inScope, inElement, outData);
}

//	MidBump::Initialize
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ComponentResult MidBump::Initialize()
{
    ComponentResult result = AUEffectBase::Initialize();
    if (result == noErr)
        Reset(kAudioUnitScope_Global, 0);
    return result;
}

#pragma mark ____MidBumpEffectKernel



//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::MidBumpKernel::Reset()
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void		MidBump::MidBumpKernel::Reset()
{
	for(int x = 0; x < mbp_total; x++) mbp[x] = 0.0;
	fpd = 1.0; while (fpd < 16386) fpd = rand()*UINT32_MAX;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//	MidBump::MidBumpKernel::Process
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void		MidBump::MidBumpKernel::Process(	const Float32 	*inSourceP,
                                                    Float32		 	*inDestP,
                                                    UInt32 			inFramesToProcess,
                                                    UInt32			inNumChannels, 
                                                    bool			&ioSilence )
{
	UInt32 nSampleFrames = inFramesToProcess;
	const Float32 *sourceP = inSourceP;
	Float32 *destP = inDestP;
	double overallscale = 1.0;
	overallscale /= 48000.0;
	overallscale *= GetSampleRate();
	bool oversample = (overallscale < 1.2);
	
	double highOut = GetParameter( kParam_HIG );
	double highFreq = (pow(GetParameter( kParam_HIF )+0.618,2.0))/overallscale;
	double highQ = 0.51-(GetParameter( kParam_HIQ )*((highOut*0.125)+0.875)*0.5);
	if (highOut > 0.0) highOut = sqrt((pow(highOut,3.0)/highFreq)/highQ);
	if (oversample) highFreq *= 0.5;
	
	double midOut = GetParameter( kParam_HMG );
	double midFreq = ((pow(GetParameter( kParam_HMF )+0.1,3.0))*0.07)/overallscale;
	double midQ = 0.251-(GetParameter( kParam_HMQ )*((midOut*0.125)+0.875)*0.25);
	if (midOut > 0.0) midOut = sqrt((pow(midOut,3.0)/midFreq)/midQ);
	
	double lowOut = GetParameter( kParam_LSG );
	double lowFreq = (pow(GetParameter( kParam_LSF )+0.25,4.0)*0.00015)/overallscale;
	double lowQ = 0.1251-(GetParameter( kParam_LSQ )*((lowOut*0.125)+0.875)*0.125);
	if (lowOut > 0.0) lowOut = sqrt((pow(lowOut,3.0)/lowFreq)/lowQ);
			
	double mbpPad = 1.0/fmin(1.0+highOut+midOut+lowOut,1.0);
	
	while (nSampleFrames-- > 0) {
		double inputSample = *sourceP;
		if (fabs(inputSample)<1.18e-23) inputSample = fpd * 1.18e-17;
		
		double mbpSample = inputSample; //we need a clean reference
		inputSample *= mbpPad;
		
		if (oversample) {
			mbp[mbp_highNL] = highFreq*mbp[mbp_highOL] + mbp[mbp_highNL];
			mbp[mbp_highOL] = highFreq*(highQ*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(highQ*mbp[mbp_highOL]) + mbp[mbp_highOL];
			mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
			mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
			mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
			mbp[mbp_highLastL] = mbpSample;
		}
		
		mbp[mbp_highNL] = highFreq*mbp[mbp_highOL] + mbp[mbp_highNL];
		mbp[mbp_highOL] = highFreq*(highQ*mbpSample)-mbp[mbp_highNL]-(highQ*mbp[mbp_highOL]) + mbp[mbp_highOL];
		mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
		mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
		mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
		inputSample = mbp[mbp_highCL]*highOut + inputSample;

		
		
		mbp[mbp_midNL] = midFreq*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
		mbp[mbp_midOL] = midFreq*(midQ*mbpSample)-mbp[mbp_midNL]-(midQ*mbp[mbp_midOL]) + mbp[mbp_midOL];
		mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
		mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
		mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
		mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
		inputSample = mbp[mbp_midDL]*midOut + inputSample;
		
		mbp[mbp_lowNL] = lowFreq*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
		mbp[mbp_lowOL] = lowFreq*(lowQ*mbpSample)-mbp[mbp_lowNL]-(lowQ*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
		mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
		mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
		mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
		mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
		mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
		inputSample = mbp[mbp_lowEL]*lowOut + inputSample;
		
		
		//begin 32 bit floating point dither
		int expon; frexpf((float)inputSample, &expon);
		fpd ^= fpd << 13; fpd ^= fpd >> 17; fpd ^= fpd << 5;
		inputSample += ((double(fpd)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
		//end 32 bit floating point dither
		
		*destP = inputSample;
		
		sourceP += inNumChannels; destP += inNumChannels;
	}
}
