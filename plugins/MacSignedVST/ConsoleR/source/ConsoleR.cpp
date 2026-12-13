/* ========================================
 *  ConsoleR - ConsoleR.h
 *  Copyright (c) airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __ConsoleR_H
#include "ConsoleR.h"
#endif

AudioEffect* createEffectInstance(audioMasterCallback audioMaster) {return new ConsoleR(audioMaster);}

ConsoleR::ConsoleR(audioMasterCallback audioMaster) :
    AudioEffectX(audioMaster, kNumPrograms, kNumParameters)
{
	MDE = 0.0;
	SMO = 0.5;
	HIP = 0.0;
	MOR = 0.1;
	RAT = 0.0;
	ATK = 0.382;
	RLS = 0.618;
		
	HIG = 0.0;
	HIF = 0.5;
	HIQ = 0.5;
	HMG = 0.0;
	HMF = 0.5;
	HMQ = 0.5;
	LSG = 0.0;
	LSF = 0.5;
	LSQ = 0.5;
	
	PAN = 0.5;
	FAD = 1.0;
	
	for (int x = 0; x < bezier_total; x++) bezier[x] = 0.0;
	//Control Smoothing
	bezier[bezierThresh] = bezier[bezierThresh_A] = bezier[bezierThresh_B] = bezier[bezierThresh_C] = 2.0;
	bezier[bezierHighF] = bezier[bezierHighF_A] = bezier[bezierHighF_B] = bezier[bezierHighF_C] = 0.75;
	bezier[bezierHighQ] = bezier[bezierHighQ_A] = bezier[bezierHighQ_B] = bezier[bezierHighQ_C] = 0.25;
	bezier[bezierMidF] = bezier[bezierMidF_A] = bezier[bezierMidF_B] = bezier[bezierMidF_C] = 0.025;
	bezier[bezierMidQ] = bezier[bezierMidQ_A] = bezier[bezierMidQ_B] = bezier[bezierMidQ_C] = 0.25;
	bezier[bezierLowF] = bezier[bezierLowF_A] = bezier[bezierLowF_B] = bezier[bezierLowF_C] = 0.00005;
	bezier[bezierLowQ] = bezier[bezierLowQ_A] = bezier[bezierLowQ_B] = bezier[bezierLowQ_C] = 0.25;
	bezier[bezierMbpPad] = bezier[bezierMbpPad_A] = bezier[bezierMbpPad_B] = bezier[bezierMbpPad_C] = 1.0;
	//Parameters that might be trouble if starting up at 0.0
	
	rbSampleL = rbSampleR = 0.0;
	
	for (int x = 0; x < bez_total; x++) bezComp[x] = 0.0;
	//Dynamics3
	
	for(int x = 0; x < mbp_total; x++) mbp[x] = 0.0;
	
	for (int x = 0; x < bip_total; x++) bip[x] = 0.0;
	bip_delta = 0.0;
	
	fpdL = 1.0; while (fpdL < 16386) fpdL = rand()*UINT32_MAX;
	fpdR = 1.0; while (fpdR < 16386) fpdR = rand()*UINT32_MAX;
	//this is reset: values being initialized only once. Startup values, whatever they are.
	
    _canDo.insert("plugAsChannelInsert"); // plug-in can be used as a channel insert effect.
    _canDo.insert("plugAsSend"); // plug-in can be used as a send effect.
    _canDo.insert("x2in2out"); 
    setNumInputs(kNumInputs);
    setNumOutputs(kNumOutputs);
    setUniqueID(kUniqueId);
    canProcessReplacing();     // supports output replacing
    canDoubleReplacing();      // supports double precision processing
	programsAreChunks(true);
    vst_strncpy (_programName, "Default", kVstMaxProgNameLen); // default program name
}

ConsoleR::~ConsoleR() {}
VstInt32 ConsoleR::getVendorVersion () {return 1000;}
void ConsoleR::setProgramName(char *name) {vst_strncpy (_programName, name, kVstMaxProgNameLen);}
void ConsoleR::getProgramName(char *name) {vst_strncpy (name, _programName, kVstMaxProgNameLen);}
//airwindows likes to ignore this stuff. Make your own programs, and make a different plugin rather than
//trying to do versioning and preventing people from using older versions. Maybe they like the old one!

static float pinParameter(float data)
{
	if (data < 0.0f) return 0.0f;
	if (data > 1.0f) return 1.0f;
	return data;
}

VstInt32 ConsoleR::getChunk (void** data, bool isPreset)
{
	float *chunkData = (float *)calloc(kNumParameters, sizeof(float));
	
	chunkData[0] = MDE;
	chunkData[1] = SMO;
	chunkData[2] = HIP;
	chunkData[3] = MOR;
	chunkData[4] = RAT;
	chunkData[5] = ATK;
	chunkData[6] = RLS;
		
	chunkData[7] = HIG;
	chunkData[8] = HIF;
	chunkData[9] = HIQ;
	chunkData[10] = HMG;
	chunkData[11] = HMF;
	chunkData[12] = HMQ;
	chunkData[13] = LSG;
	chunkData[14] = LSF;
	chunkData[15] = LSQ;
	
	chunkData[16] = PAN;
	chunkData[17] = FAD;
	/* Note: The way this is set up, it will break if you manage to save settings on an Intel
	 machine and load them on a PPC Mac. However, it's fine if you stick to the machine you 
	 started with. */
	
	*data = chunkData;
	return kNumParameters * sizeof(float);
}

VstInt32 ConsoleR::setChunk (void* data, VstInt32 byteSize, bool isPreset)
{	
	float *chunkData = (float *)data;
	
	MDE = pinParameter(chunkData[0]);
	SMO = pinParameter(chunkData[1]);
	HIP = pinParameter(chunkData[2]);
	MOR = pinParameter(chunkData[3]);
	RAT = pinParameter(chunkData[4]);
	ATK = pinParameter(chunkData[5]);
	RLS = pinParameter(chunkData[6]);
		
	HIG = pinParameter(chunkData[7]);
	HIF = pinParameter(chunkData[8]);
	HIQ = pinParameter(chunkData[9]);
	HMG = pinParameter(chunkData[10]);
	HMF = pinParameter(chunkData[11]);
	HMQ = pinParameter(chunkData[12]);
	LSG = pinParameter(chunkData[13]);
	LSF = pinParameter(chunkData[14]);
	LSQ = pinParameter(chunkData[15]);
	
	PAN = pinParameter(chunkData[16]);
	FAD = pinParameter(chunkData[17]);
	/* We're ignoring byteSize as we found it to be a filthy liar */
	
	/* calculate any other fields you need here - you could copy in 
	 code from setParameter() here. */
	return 0;
}

void ConsoleR::setParameter(VstInt32 index, float value) {
    switch (index) {
			
		case kParamMDE: MDE = value; break;
        case kParamSMO: SMO = value; break;
		case kParamHIP: HIP = value; break;
		case kParamMOR: MOR = value; break;
        case kParamRAT: RAT = value; break;
        case kParamATK: ATK = value; break;
        case kParamRLS: RLS = value; break;
			
        case kParamHIG: HIG = value; break;
        case kParamHIF: HIF = value; break;
        case kParamHIQ: HIQ = value; break;
        case kParamHMG: HMG = value; break;
        case kParamHMF: HMF = value; break;
        case kParamHMQ: HMQ = value; break;
        case kParamLSG: LSG = value; break;
        case kParamLSF: LSF = value; break;
        case kParamLSQ: LSQ = value; break;
		
		case kParamPAN: PAN = value; break;
        case kParamFAD: FAD = value; break;
        default: throw; // unknown parameter, shouldn't happen!
    }
}

float ConsoleR::getParameter(VstInt32 index) {
    switch (index) {
        case kParamMDE: return MDE; break;
        case kParamSMO: return SMO; break;
        case kParamHIP: return HIP; break;
        case kParamMOR: return MOR; break;
        case kParamRAT: return RAT; break;
        case kParamATK: return ATK; break;
        case kParamRLS: return RLS; break;
		
        case kParamHIG: return HIG; break;
        case kParamHIF: return HIF; break;
        case kParamHIQ: return HIQ; break;
		case kParamHMG: return HMG; break;
        case kParamHMF: return HMF; break;
        case kParamHMQ: return HMQ; break;
        case kParamLSG: return LSG; break;
        case kParamLSF: return LSF; break;
        case kParamLSQ: return LSQ; break;
		
		case kParamPAN: return PAN; break;
        case kParamFAD: return FAD; break;
        default: break; // unknown parameter, shouldn't happen!
    } return 0.0; //we only need to update the relevant name, this is simple to manage
}

void ConsoleR::getParameterName(VstInt32 index, char *text) {
    switch (index) {
        case kParamMDE: vst_strncpy (text, "Cha/Bus", kVstMaxParamStrLen); break;
        case kParamSMO: vst_strncpy (text, "Smooth", kVstMaxParamStrLen); break;
		case kParamHIP: vst_strncpy (text, "Hipass", kVstMaxParamStrLen); break;
		case kParamMOR: vst_strncpy (text, "Drive", kVstMaxParamStrLen); break;
		case kParamRAT: vst_strncpy (text, "Comp", kVstMaxParamStrLen); break;
		case kParamATK: vst_strncpy (text, "Attack", kVstMaxParamStrLen); break;
		case kParamRLS: vst_strncpy (text, "Release", kVstMaxParamStrLen); break;
		
        case kParamHIG: vst_strncpy (text, "High", kVstMaxParamStrLen); break;
		case kParamHIF: vst_strncpy (text, "HighF", kVstMaxParamStrLen); break;
		case kParamHIQ: vst_strncpy (text, "HighQ", kVstMaxParamStrLen); break;
		case kParamHMG: vst_strncpy (text, "Mid", kVstMaxParamStrLen); break;
		case kParamHMF: vst_strncpy (text, "MidF", kVstMaxParamStrLen); break;
		case kParamHMQ: vst_strncpy (text, "MidQ", kVstMaxParamStrLen); break;
		case kParamLSG: vst_strncpy (text, "Low", kVstMaxParamStrLen); break;
		case kParamLSF: vst_strncpy (text, "LowF", kVstMaxParamStrLen); break;
		case kParamLSQ: vst_strncpy (text, "LowQ", kVstMaxParamStrLen); break;
		
		case kParamPAN: vst_strncpy (text, "Pan", kVstMaxParamStrLen); break;
		case kParamFAD: vst_strncpy (text, "Fader", kVstMaxParamStrLen); break;
        default: break; // unknown parameter, shouldn't happen!
    } //this is our labels for displaying in the VST host
}

void ConsoleR::getParameterDisplay(VstInt32 index, char *text) {
    switch (index) {
        case kParamMDE: float2string (MDE, text, kVstMaxParamStrLen); break;
        case kParamSMO: float2string (SMO, text, kVstMaxParamStrLen); break;
        case kParamHIP: float2string (HIP, text, kVstMaxParamStrLen); break;
        case kParamMOR: float2string (MOR, text, kVstMaxParamStrLen); break;
        case kParamRAT: float2string (RAT, text, kVstMaxParamStrLen); break;
        case kParamATK: float2string (ATK, text, kVstMaxParamStrLen); break;
        case kParamRLS: float2string (RLS, text, kVstMaxParamStrLen); break;
		
        case kParamHIG: float2string (HIG, text, kVstMaxParamStrLen); break;
        case kParamHIF: float2string (HIF, text, kVstMaxParamStrLen); break;
        case kParamHIQ: float2string (HIQ, text, kVstMaxParamStrLen); break;
        case kParamHMG: float2string (HMG, text, kVstMaxParamStrLen); break;
        case kParamHMF: float2string (HMF, text, kVstMaxParamStrLen); break;
        case kParamHMQ: float2string (HMQ, text, kVstMaxParamStrLen); break;
        case kParamLSG: float2string (LSG, text, kVstMaxParamStrLen); break;
        case kParamLSF: float2string (LSF, text, kVstMaxParamStrLen); break;
        case kParamLSQ: float2string (LSQ, text, kVstMaxParamStrLen); break;
		
		case kParamPAN: float2string (PAN, text, kVstMaxParamStrLen); break;
        case kParamFAD: float2string (FAD, text, kVstMaxParamStrLen); break;
        default: break; // unknown parameter, shouldn't happen!
	} //this displays the values and handles 'popups' where it's discrete choices
}

void ConsoleR::getParameterLabel(VstInt32 index, char *text) {
    switch (index) {
        case kParamMDE: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamSMO: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamHIP: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamMOR: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamRAT: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamATK: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamRLS: vst_strncpy (text, "", kVstMaxParamStrLen); break;
		
        case kParamHIG: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamHIF: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamHIQ: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamHMG: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamHMF: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamHMQ: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamLSG: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamLSF: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamLSQ: vst_strncpy (text, "", kVstMaxParamStrLen); break;
		
		case kParamPAN: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamFAD: vst_strncpy (text, "", kVstMaxParamStrLen); break;
		default: break; // unknown parameter, shouldn't happen!
    }
}

VstInt32 ConsoleR::canDo(char *text) 
{ return (_canDo.find(text) == _canDo.end()) ? -1: 1; } // 1 = yes, -1 = no, 0 = don't know

bool ConsoleR::getEffectName(char* name) {
    vst_strncpy(name, "ConsoleR", kVstMaxProductStrLen); return true;
}

VstPlugCategory ConsoleR::getPlugCategory() {return kPlugCategEffect;}

bool ConsoleR::getProductString(char* text) {
  	vst_strncpy (text, "airwindows ConsoleR", kVstMaxProductStrLen); return true;
}

bool ConsoleR::getVendorString(char* text) {
  	vst_strncpy (text, "airwindows", kVstMaxVendorStrLen); return true;
}
