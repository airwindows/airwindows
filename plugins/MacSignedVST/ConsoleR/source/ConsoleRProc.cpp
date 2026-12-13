/* ========================================
 *  ConsoleR - ConsoleR.h
 *  Copyright (c) airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __ConsoleR_H
#include "ConsoleR.h"
#endif

void ConsoleR::processReplacing(float **inputs, float **outputs, VstInt32 sampleFrames) 
{
	VstInt32 nPrescanFrames = sampleFrames;
    float* prescanL  =  inputs[0];
    float* prescanR  =  inputs[1];
	double highestSample = 0.0;
	while (--nPrescanFrames >= 0) {
		if (highestSample < fabs(*prescanL)) highestSample = fabs(*prescanL);
		if (highestSample < fabs(*prescanR)) highestSample = fabs(*prescanR);
		prescanL++;
		prescanR++;
	} //this is the prescan for Dynamics4
	
    float* in1  =  inputs[0];
    float* in2  =  inputs[1];
    float* out1 = outputs[0];
    float* out2 = outputs[1];
	
	double overallscale = 1.0;
	overallscale /= 48000.0;
	overallscale *= getSampleRate();
	bool oversample = (overallscale < 1.2);
	double bezierRez = fmax(pow((1.0-SMO)*0.25,3.0)/overallscale,0.00001); 
	int stepped = 999999; if (bezierRez > 0.000001) stepped = (int)(1.0/bezierRez); bezierRez = 0.99999999/stepped;
	const double bezierTrim = 1.0-(bezierRez*((double)stepped/(stepped+1.0)));
	//manages the overall Bezier control smoothing system plugin-wide	
	
	double bezRez = fmax(pow((1.0-ATK)*0.4,4.0)/overallscale,0.0001); 
	bezRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
	stepped = 999999; if (bezRez > 0.000001) stepped = (int)(1.0/bezRez);
	bezRez = 0.99999999 / stepped;
	const double bezTrim = 1.0-(bezRez*((double)stepped/(stepped+1.0)));
	double sloRez = fmax(pow((1.0-RLS)*0.4,4.0)/overallscale,0.00001);
	sloRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
	double pluginMode = MDE;
 	//Dynamics4 stepped elements
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		
		if (pluginMode > 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 0.6180339887498949));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 0.6180339887498949));
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 0.6180339887498949));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 0.6180339887498949));
			bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
			bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
			bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
			bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
			bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
			inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            if (pluginMode < 1.0f) {
                inputSampleL = (dryL*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleL*((pluginMode-0.5)*2.0));
                inputSampleR = (dryR*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleR*((pluginMode-0.5)*2.0));
            }
        } //engage pluginMode, buss		
		
		//begin Bezier control smoothing engine
		bezier[bezier_cycle] += bezierRez;
		if (bezier[bezier_cycle] > bezierTrim) {bezier[bezier_cycle] = 0.0;
			bezier[bezierRetroB_C] =  bezier[bezierRetroB_B];  bezier[bezierRetroB_B] =  bezier[bezierRetroB_A];
			bezier[bezierHigh_C] =  bezier[bezierHigh_B];  bezier[bezierHigh_B] =  bezier[bezierHigh_A];
			bezier[bezierHmid_C] =  bezier[bezierHmid_B];  bezier[bezierHmid_B] =  bezier[bezierHmid_A];
			bezier[bezierLow_C] =  bezier[bezierLow_B];  bezier[bezierLow_B] =  bezier[bezierLow_A];
			bezier[bezierMbpPad_C] =  bezier[bezierMbpPad_B];  bezier[bezierMbpPad_B] =  bezier[bezierMbpPad_A];
			bezier[bezierHighF_C] =  bezier[bezierHighF_B];  bezier[bezierHighF_B] =  bezier[bezierHighF_A];
			bezier[bezierMidF_C] =  bezier[bezierMidF_B];  bezier[bezierMidF_B] =  bezier[bezierMidF_A];
			bezier[bezierLowF_C] =  bezier[bezierLowF_B];  bezier[bezierLowF_B] =  bezier[bezierLowF_A];
			bezier[bezierHighQ_C] =  bezier[bezierHighQ_B];  bezier[bezierHighQ_B] =  bezier[bezierHighQ_A];
			bezier[bezierMidQ_C] =  bezier[bezierMidQ_B];  bezier[bezierMidQ_B] =  bezier[bezierMidQ_A];
			bezier[bezierLowQ_C] =  bezier[bezierLowQ_B];  bezier[bezierLowQ_B] =  bezier[bezierLowQ_A];
			bezier[bezierThresh_C]= bezier[bezierThresh_B];bezier[bezierThresh_B]= bezier[bezierThresh_A];
			bezier[bezierRatio_C] = bezier[bezierRatio_B]; bezier[bezierRatio_B] = bezier[bezierRatio_A];
			bezier[bezierMore_C] =  bezier[bezierMore_B];  bezier[bezierMore_B] =  bezier[bezierMore_A];
			bezier[bezierGainL_C] = bezier[bezierGainL_B]; bezier[bezierGainL_B] = bezier[bezierGainL_A];
			bezier[bezierGainR_C] = bezier[bezierGainR_B]; bezier[bezierGainR_B] = bezier[bezierGainR_A];
			//one of these bucket brigade lines for every smoothed control
			//begin smoothed control calculations	
			
			bezier[bezierRetroB_A] = pow(HIP*0.5,2.0)/overallscale;
			//RetroBass
			bezier[bezierHigh_A] = HIG;
			bezier[bezierHighF_A] = (pow(HIF+0.618,2.0))/overallscale;
			bezier[bezierHighQ_A] = 0.51-(HIQ*((bezier[bezierHigh_A]*0.125)+0.875)*0.5);
			if (bezier[bezierHigh_A] > 0.0) bezier[bezierHigh_A] = sqrt((pow(bezier[bezierHigh_A],3.0)/bezier[bezierHighF_A])/bezier[bezierHighQ_A]);
			if (oversample) bezier[bezierHighF_A] *= 0.5;
			bezier[bezierHmid_A] = HMG;
			bezier[bezierMidF_A] = ((pow(HMF+0.1,3.0))*0.07)/overallscale;
			bezier[bezierMidQ_A] = 0.251-(HMQ*((bezier[bezierHmid_A]*0.125)+0.875)*0.25);
			if (bezier[bezierHmid_A] > 0.0) bezier[bezierHmid_A] = sqrt((pow(bezier[bezierHmid_A],3.0)/bezier[bezierMidF_A])/bezier[bezierMidQ_A]);
			bezier[bezierLow_A] = LSG;
			bezier[bezierLowF_A] = (pow(LSF+0.25,4.0)*0.00015)/overallscale;
			bezier[bezierLowQ_A] = 0.1251-(LSQ*((bezier[bezierLow_A]*0.125)+0.875)*0.125);
			if (bezier[bezierLow_A] > 0.0) bezier[bezierLow_A] = sqrt((pow(bezier[bezierLow_A],3.0)/bezier[bezierLowF_A])/bezier[bezierLowQ_A]);
			bezier[bezierMbpPad_A] = 1.0/fmin(1.0+bezier[bezierHigh_A]+bezier[bezierHmid_A]+bezier[bezierLow_A],1.0);
			//MidBump EQs
			bezier[bezierThresh_A] = pow(RAT+0.6180339887498949,2.0)*1.6180339887498949;
			bezier[bezierRatio_A] = pow(1.0-RAT,1.6180339887498949);
			//Dynamics3
			bezier[bezierMore_A] = MOR*10.0;
			//TapeHack
			double gain = pow(FAD,2.0)*1.414213562373094; //Pan will pad this
			bezier[bezierGainL_A] = gain*sin(M_PI_2-(PAN*M_PI_2));
			bezier[bezierGainR_A] = gain*sin(PAN*M_PI_2);
			//Fader and Pan
			//end expensive control calculations
		} 
		const double lerp = bezier[bezier_cycle]; //with this many controls we'll make temp variables
		const double La = (1.0-lerp)*(1.0-lerp); const double Lb = 2.0*(1.0-lerp)*lerp; const double Lc = lerp*lerp;
		//if newest update does not equal current state, THEN run bezier smoothing
		if (bezier[bezierRetroB] != bezier[bezierRetroB_A]) bezier[bezierRetroB] = (bezier[bezierRetroB_B] + (bezier[bezierRetroB_C]*La) + (bezier[bezierRetroB_B]*Lb) + (bezier[bezierRetroB_A]*Lc))*0.5;
		if (bezier[bezierHigh] != bezier[bezierHigh_A]) bezier[bezierHigh] = (bezier[bezierHigh_B] + (bezier[bezierHigh_C]*La) + (bezier[bezierHigh_B]*Lb) + (bezier[bezierHigh_A]*Lc))*0.5;
		if (bezier[bezierHmid] != bezier[bezierHmid_A]) bezier[bezierHmid] = (bezier[bezierHmid_B] + (bezier[bezierHmid_C]*La) + (bezier[bezierHmid_B]*Lb) + (bezier[bezierHmid_A]*Lc))*0.5;
		if (bezier[bezierLow] != bezier[bezierLow_A]) bezier[bezierLow] = (bezier[bezierLow_B] + (bezier[bezierLow_C]*La) + (bezier[bezierLow_B]*Lb) + (bezier[bezierLow_A]*Lc))*0.5;
		if (bezier[bezierMbpPad] != bezier[bezierMbpPad_A]) bezier[bezierMbpPad] = (bezier[bezierMbpPad_B] + (bezier[bezierMbpPad_C]*La) + (bezier[bezierMbpPad_B]*Lb) + (bezier[bezierMbpPad_A]*Lc))*0.5;
		if (bezier[bezierHighF] != bezier[bezierHighF_A]) bezier[bezierHighF] = (bezier[bezierHighF_B] + (bezier[bezierHighF_C]*La) + (bezier[bezierHighF_B]*Lb) + (bezier[bezierHighF_A]*Lc))*0.5;
		if (bezier[bezierMidF] != bezier[bezierMidF_A]) bezier[bezierMidF] = (bezier[bezierMidF_B] + (bezier[bezierMidF_C]*La) + (bezier[bezierMidF_B]*Lb) + (bezier[bezierMidF_A]*Lc))*0.5;
		if (bezier[bezierLowF] != bezier[bezierLowF_A]) bezier[bezierLowF] = (bezier[bezierLowF_B] + (bezier[bezierLowF_C]*La) + (bezier[bezierLowF_B]*Lb) + (bezier[bezierLowF_A]*Lc))*0.5;
		if (bezier[bezierHighQ] != bezier[bezierHighQ_A]) bezier[bezierHighQ] = (bezier[bezierHighQ_B] + (bezier[bezierHighQ_C]*La) + (bezier[bezierHighQ_B]*Lb) + (bezier[bezierHighQ_A]*Lc))*0.5;
		if (bezier[bezierMidQ] != bezier[bezierMidQ_A]) bezier[bezierMidQ] = (bezier[bezierMidQ_B] + (bezier[bezierMidQ_C]*La) + (bezier[bezierMidQ_B]*Lb) + (bezier[bezierMidQ_A]*Lc))*0.5;
		if (bezier[bezierLowQ] != bezier[bezierLowQ_A]) bezier[bezierLowQ] = (bezier[bezierLowQ_B] + (bezier[bezierLowQ_C]*La) + (bezier[bezierLowQ_B]*Lb) + (bezier[bezierLowQ_A]*Lc))*0.5;
		if (bezier[bezierThresh] != bezier[bezierThresh_A]) bezier[bezierThresh] = (bezier[bezierThresh_B] + (bezier[bezierThresh_C]*La) + (bezier[bezierThresh_B]*Lb) + (bezier[bezierThresh_A]*Lc))*0.5;
		if (bezier[bezierRatio] != bezier[bezierRatio_A]) bezier[bezierRatio] = (bezier[bezierRatio_B] + (bezier[bezierRatio_C]*La) + (bezier[bezierRatio_B]*Lb) + (bezier[bezierRatio_A]*Lc))*0.5;
		if (bezier[bezierMore] != bezier[bezierMore_A]) bezier[bezierMore] = (bezier[bezierMore_B] + (bezier[bezierMore_C]*La) + (bezier[bezierMore_B]*Lb) + (bezier[bezierMore_A]*Lc))*0.5;
		if (bezier[bezierGainL] != bezier[bezierGainL_A]) bezier[bezierGainL] = (bezier[bezierGainL_B] + (bezier[bezierGainL_C]*La) + (bezier[bezierGainL_B]*Lb) + (bezier[bezierGainL_A]*Lc))*0.5;
		if (bezier[bezierGainR] != bezier[bezierGainR_A]) bezier[bezierGainR] = (bezier[bezierGainR_B] + (bezier[bezierGainR_C]*La) + (bezier[bezierGainR_B]*Lb) + (bezier[bezierGainR_A]*Lc))*0.5;
		//end Bezier control smoothing engine
		
		//begin RetroBass
		rbSampleL = (rbSampleL * (1.0-bezier[bezierRetroB]))+(inputSampleL*bezier[bezierRetroB]);
		if (fabs(rbSampleL)>1.18e-37) {
			bip_delta = inputSampleL; //delta can be just local and re-used
			inputSampleL *= rbSampleL*0.96;
			inputSampleL = ((inputSampleL*inputSampleL) * -0.166666666666666)*(inputSampleL*inputSampleL) + inputSampleL;
			inputSampleL /= rbSampleL*0.96;
			bip[bip_drbLA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_drbLB] = bip[bip_prbLA]-bip[bip_drbLA]; bip[bip_prbLA] = bip[bip_drbLA];//velocity
			bip[bip_drbLC] = bip[bip_prbLB]-bip[bip_drbLB]; bip[bip_prbLB] = bip[bip_drbLB];//acceleration
			bip[bip_drbLD] = bip[bip_prbLC]-bip[bip_drbLC]; bip[bip_prbLC] = bip[bip_drbLC];//jerk
			double bip_drbE = bip[bip_prbLD]-bip[bip_drbLD]; bip[bip_prbLD] = bip[bip_drbLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_drbLC])*0.0618)+(fabs(bip[bip_drbLD])*-0.05982)+(fabs(bip_drbE)*0.0206));
		}
		inputSampleL -= rbSampleL*0.92;
		rbSampleR = (rbSampleR * (1.0-bezier[bezierRetroB]))+(inputSampleR*bezier[bezierRetroB]);
		if (fabs(rbSampleR)>1.18e-37) {
			bip_delta = inputSampleR; //delta can be just local and re-used
			inputSampleR *= rbSampleR*0.96;
			inputSampleR = ((inputSampleR*inputSampleR) * -0.166666666666666)*(inputSampleR*inputSampleR) + inputSampleR;
			inputSampleR /= rbSampleR*0.96;
			bip[bip_drbRA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
			bip[bip_drbRB] = bip[bip_prbRA]-bip[bip_drbRA]; bip[bip_prbRA] = bip[bip_drbRA];//velocity
			bip[bip_drbRC] = bip[bip_prbRB]-bip[bip_drbRB]; bip[bip_prbRB] = bip[bip_drbRB];//acceleration
			bip[bip_drbRD] = bip[bip_prbRC]-bip[bip_drbRC]; bip[bip_prbRC] = bip[bip_drbRC];//jerk
			double bip_drbE = bip[bip_prbRD]-bip[bip_drbRD]; bip[bip_prbRD] = bip[bip_drbRD];//snap
			inputSampleR *= (1.0+(fabs(bip[bip_drbRC])*0.0618)+(fabs(bip[bip_drbRD])*-0.05982)+(fabs(bip_drbE)*0.0206));
		}
		inputSampleR -= rbSampleR*0.92;
		//end RetroBass
		
		//begin Trim
		if (bezier[bezierMore] != 1.0) {inputSampleL *= bezier[bezierMore]; inputSampleR *= bezier[bezierMore];}
		//end Trim
		
		//begin Dynamics4
		double dryCompL = inputSampleL;
		double dryCompR = inputSampleR;
		inputSampleL *= (bezComp[bez_comp]/bezier[bezierThresh]);
		inputSampleR *= (bezComp[bez_comp]/bezier[bezierThresh]);
		double ctrl = fmin(highestSample*bezier[bezierMore],sqrt(bezier[bezierThresh])*bezComp[bez_comp]*0.6180339887498949);
		bezComp[bez_min] = fmax(bezComp[bez_min]-sloRez,ctrl);
		bezComp[bez_Ctrl] += (bezComp[bez_min] * bezRez);
		bezComp[bez_cycle] += bezRez;
		if (bezComp[bez_cycle] > bezTrim) {bezComp[bez_cycle] = 0.0;
			bezComp[bez_C] = bezComp[bez_B]; bezComp[bez_B] = bezComp[bez_A];
			bezComp[bez_A] = bezComp[bez_Ctrl]; bezComp[bez_Ctrl] = 0.0;}
		double X = bezComp[bez_cycle];
		bezComp[bez_comp] = bezComp[bez_B]+(bezComp[bez_C]*(1.0-X)*(1.0-X))+(bezComp[bez_B]*2.0*(1.0-X)*X)+(bezComp[bez_A]*X*X);
		bezComp[bez_comp] = ((1.0-(fmin(bezComp[bez_comp],0.9999))));
		inputSampleL = inputSampleL*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
		inputSampleL += dryCompL*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
		inputSampleR = inputSampleR*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
		inputSampleR += dryCompR*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
		//end Dynamics4
		
		//begin TapeHack
		inputSampleL *= bezier[bezierMore];
		bip_delta = inputSampleL; //delta can be just local and re-used
		inputSampleL = fmax(fmin(inputSampleL,2.305929007734908),-2.305929007734908);
		double addtwo = inputSampleL * inputSampleL;
		double empower = inputSampleL * addtwo; // inputSample to the third power
		inputSampleL -= (empower / 6.0);
		empower *= addtwo; // to the fifth power
		inputSampleL += (empower / 69.0);
		empower *= addtwo; //seventh
		inputSampleL -= (empower / 2530.08);
		empower *= addtwo; //ninth
		inputSampleL += (empower / 224985.6);
		empower *= addtwo; //eleventh
		inputSampleL -= (empower / 9979200.0f);
		//this is a degenerate form of a Taylor Series to approximate sin()
		bip[bip_dvAA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
		bip[bip_dvAB] = bip[bip_pvAA]-bip[bip_dvAA]; bip[bip_pvAA] = bip[bip_dvAA];//velocity
		bip[bip_dvAC] = bip[bip_pvAB]-bip[bip_dvAB]; bip[bip_pvAB] = bip[bip_dvAB];//acceleration
		bip[bip_dvAD] = bip[bip_pvAC]-bip[bip_dvAC]; bip[bip_pvAC] = bip[bip_dvAC];//jerk
		double bip_dvE = bip[bip_pvAD]-bip[bip_dvAD]; bip[bip_pvAD] = bip[bip_dvAD];//snap
		inputSampleL *= (1.0+(fabs(bip[bip_dvAC])*0.0618)+(fabs(bip[bip_dvAD])*-0.05982)+(fabs(bip_dvE)*0.0206));
		
		inputSampleR *= bezier[bezierMore];
		bip_delta = inputSampleR; //delta can be just local and re-used
		inputSampleR = fmax(fmin(inputSampleR,2.305929007734908),-2.305929007734908);
		addtwo = inputSampleR * inputSampleR;
		empower = inputSampleR * addtwo; // inputSample to the third power
		inputSampleR -= (empower / 6.0);
		empower *= addtwo; // to the fifth power
		inputSampleR += (empower / 69.0);
		empower *= addtwo; //seventh
		inputSampleR -= (empower / 2530.08);
		empower *= addtwo; //ninth
		inputSampleR += (empower / 224985.6);
		empower *= addtwo; //eleventh
		inputSampleR -= (empower / 9979200.0f);
		//this is a degenerate form of a Taylor Series to approximate sin()
		bip[bip_dvBA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
		bip[bip_dvBB] = bip[bip_pvBA]-bip[bip_dvBA]; bip[bip_pvBA] = bip[bip_dvBA];//velocity
		bip[bip_dvBC] = bip[bip_pvBB]-bip[bip_dvBB]; bip[bip_pvBB] = bip[bip_dvBB];//acceleration
		bip[bip_dvBD] = bip[bip_pvBC]-bip[bip_dvBC]; bip[bip_pvBC] = bip[bip_dvBC];//jerk
		bip_dvE = bip[bip_pvBD]-bip[bip_dvBD]; bip[bip_pvBD] = bip[bip_dvBD];//snap
		inputSampleR *= (1.0+(fabs(bip[bip_dvBC])*0.0618)+(fabs(bip[bip_dvBD])*-0.05982)+(fabs(bip_dvE)*0.0206));
		//end TapeHack
		
		//begin MidBump
		double mbpSample = inputSampleL; //we need a clean reference
		inputSampleL *= bezier[bezierMbpPad];
		if (oversample) {
			mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
			mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
			mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
			mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
			mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
			mbp[mbp_highLastL] = mbpSample;
		}
		mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
		mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
		mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
		mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
		mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
		inputSampleL = mbp[mbp_highCL]*bezier[bezierHigh] + inputSampleL;
		mbp[mbp_midNL] = bezier[bezierMidF]*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
		mbp[mbp_midOL] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNL]-(bezier[bezierMidQ]*mbp[mbp_midOL]) + mbp[mbp_midOL];
		mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
		mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
		mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
		mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
		inputSampleL = mbp[mbp_midDL]*bezier[bezierHmid] + inputSampleL;
		mbp[mbp_lowNL] = bezier[bezierLowF]*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
		mbp[mbp_lowOL] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNL]-(bezier[bezierLowQ]*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
		mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
		mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
		mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
		mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
		mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
		inputSampleL = mbp[mbp_lowEL]*bezier[bezierLow] + inputSampleL;
		
		mbpSample = inputSampleR; //we need a clean reference
		inputSampleR *= bezier[bezierMbpPad];
		if (oversample) {
			mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
			mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastR]+mbpSample)*0.5)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
			mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
			mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
			mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
			mbp[mbp_highLastR] = mbpSample;
		}
		mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
		mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
		mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
		mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
		mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
		inputSampleR = mbp[mbp_highCR]*bezier[bezierHigh] + inputSampleR;
		mbp[mbp_midNR] = bezier[bezierMidF]*mbp[mbp_midOR] + mbp[mbp_midNR]; //mid peak
		mbp[mbp_midOR] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNR]-(bezier[bezierMidQ]*mbp[mbp_midOR]) + mbp[mbp_midOR];
		mbp[mbp_midAR] = 0.5*mbp[mbp_midAR] + mbp[mbp_midOR];
		mbp[mbp_midBR] = 0.5*mbp[mbp_midBR] + mbp[mbp_midAR];
		mbp[mbp_midCR] = 0.5*mbp[mbp_midCR] + mbp[mbp_midBR];
		mbp[mbp_midDR] = 0.5*mbp[mbp_midDR] + mbp[mbp_midCR];
		inputSampleR = mbp[mbp_midDR]*bezier[bezierHmid] + inputSampleR;
		mbp[mbp_lowNR] = bezier[bezierLowF]*mbp[mbp_lowOR] + mbp[mbp_lowNR]; //low peak
		mbp[mbp_lowOR] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNR]-(bezier[bezierLowQ]*mbp[mbp_lowOR]) + mbp[mbp_lowOR];
		mbp[mbp_lowAR] = 0.5*mbp[mbp_lowAR] + mbp[mbp_lowOR];
		mbp[mbp_lowBR] = 0.5*mbp[mbp_lowBR] + mbp[mbp_lowAR];
		mbp[mbp_lowCR] = 0.5*mbp[mbp_lowCR] + mbp[mbp_lowBR];
		mbp[mbp_lowDR] = 0.5*mbp[mbp_lowDR] + mbp[mbp_lowCR];
		mbp[mbp_lowER] = 0.5*mbp[mbp_lowER] + mbp[mbp_lowDR];
		inputSampleR = mbp[mbp_lowER]*bezier[bezierLow] + inputSampleR;
		//end MidBump
		
		inputSampleL *= bezier[bezierGainL];
		inputSampleR *= bezier[bezierGainR];
		//applies pan section, and smoothed fader gain
		
        if (pluginMode <= 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 1.618033988749895));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 1.618033988749895));
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 1.618033988749895));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 1.618033988749895));
			bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
			bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
			bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
			bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
			bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
			inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            if (pluginMode > 0.0f) {
                inputSampleL = (inputSampleL*(1.0-(pluginMode*2.0)))+(dryL*(pluginMode*2.0));
                inputSampleR = (inputSampleR*(1.0-(pluginMode*2.0)))+(dryR*(pluginMode*2.0));
            }
        } //engage pluginMode, channel version
		
		//begin 32 bit stereo floating point dither
		int expon; frexpf((float)inputSampleL, &expon);
		fpdL ^= fpdL << 13; fpdL ^= fpdL >> 17; fpdL ^= fpdL << 5;
		inputSampleL += ((double(fpdL)-uint32_t(0x7fffffff))  * 3.553e-44l *  pow(2,expon+62));
		frexpf((float)inputSampleR, &expon);
		fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;
		if (fpdL-fpdR < 1073741824 || fpdR-fpdL < 1073741824) {
			fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;}
		inputSampleR += ((double(fpdR)-uint32_t(0x7fffffff))  * 3.553e-44l *  pow(2,expon+62));
		
		*out1 = inputSampleL;
		*out2 = inputSampleR;

		in1++;
		in2++;
		out1++;
		out2++;
    }
}

void ConsoleR::processDoubleReplacing(double **inputs, double **outputs, VstInt32 sampleFrames) 
{
	VstInt32 nPrescanFrames = sampleFrames;
    double* prescanL  =  inputs[0];
    double* prescanR  =  inputs[1];
	double highestSample = 0.0;
	while (--nPrescanFrames >= 0) {
		if (highestSample < fabs(*prescanL)) highestSample = fabs(*prescanL);
		if (highestSample < fabs(*prescanR)) highestSample = fabs(*prescanR);
		prescanL++;
		prescanR++;
	} //this is the prescan for Dynamics4
	
    double* in1  =  inputs[0];
    double* in2  =  inputs[1];
    double* out1 = outputs[0];
    double* out2 = outputs[1];
	
	double overallscale = 1.0;
	overallscale /= 48000.0;
	overallscale *= getSampleRate();
	bool oversample = (overallscale < 1.2);
	double bezierRez = fmax(pow((1.0-SMO)*0.25,3.0)/overallscale,0.00001); 
	int stepped = 999999; if (bezierRez > 0.000001) stepped = (int)(1.0/bezierRez); bezierRez = 0.99999999/stepped;
	const double bezierTrim = 1.0-(bezierRez*((double)stepped/(stepped+1.0)));
	//manages the overall Bezier control smoothing system plugin-wide	
	
	double bezRez = fmax(pow((1.0-ATK)*0.4,4.0)/overallscale,0.0001); 
	bezRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
	stepped = 999999; if (bezRez > 0.000001) stepped = (int)(1.0/bezRez);
	bezRez = 0.99999999 / stepped;
	const double bezTrim = 1.0-(bezRez*((double)stepped/(stepped+1.0)));
	double sloRez = fmax(pow((1.0-RLS)*0.4,4.0)/overallscale,0.00001);
	sloRez /= (2.0/pow(overallscale,0.5-((overallscale-1.0)*0.0375)));
	double pluginMode = MDE;
 	//Dynamics4 stepped elements
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		
		if (pluginMode > 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 0.6180339887498949));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 0.6180339887498949));
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 0.6180339887498949));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 0.6180339887498949));
			bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
			bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
			bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
			bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
			bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
			inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            if (pluginMode < 1.0f) {
                inputSampleL = (dryL*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleL*((pluginMode-0.5)*2.0));
                inputSampleR = (dryR*(1.0-((pluginMode-0.5)*2.0))) + (inputSampleR*((pluginMode-0.5)*2.0));
            }
        } //engage pluginMode, buss		
		
		//begin Bezier control smoothing engine
		bezier[bezier_cycle] += bezierRez;
		if (bezier[bezier_cycle] > bezierTrim) {bezier[bezier_cycle] = 0.0;
			bezier[bezierRetroB_C] =  bezier[bezierRetroB_B];  bezier[bezierRetroB_B] =  bezier[bezierRetroB_A];
			bezier[bezierHigh_C] =  bezier[bezierHigh_B];  bezier[bezierHigh_B] =  bezier[bezierHigh_A];
			bezier[bezierHmid_C] =  bezier[bezierHmid_B];  bezier[bezierHmid_B] =  bezier[bezierHmid_A];
			bezier[bezierLow_C] =  bezier[bezierLow_B];  bezier[bezierLow_B] =  bezier[bezierLow_A];
			bezier[bezierMbpPad_C] =  bezier[bezierMbpPad_B];  bezier[bezierMbpPad_B] =  bezier[bezierMbpPad_A];
			bezier[bezierHighF_C] =  bezier[bezierHighF_B];  bezier[bezierHighF_B] =  bezier[bezierHighF_A];
			bezier[bezierMidF_C] =  bezier[bezierMidF_B];  bezier[bezierMidF_B] =  bezier[bezierMidF_A];
			bezier[bezierLowF_C] =  bezier[bezierLowF_B];  bezier[bezierLowF_B] =  bezier[bezierLowF_A];
			bezier[bezierHighQ_C] =  bezier[bezierHighQ_B];  bezier[bezierHighQ_B] =  bezier[bezierHighQ_A];
			bezier[bezierMidQ_C] =  bezier[bezierMidQ_B];  bezier[bezierMidQ_B] =  bezier[bezierMidQ_A];
			bezier[bezierLowQ_C] =  bezier[bezierLowQ_B];  bezier[bezierLowQ_B] =  bezier[bezierLowQ_A];
			bezier[bezierThresh_C]= bezier[bezierThresh_B];bezier[bezierThresh_B]= bezier[bezierThresh_A];
			bezier[bezierRatio_C] = bezier[bezierRatio_B]; bezier[bezierRatio_B] = bezier[bezierRatio_A];
			bezier[bezierMore_C] =  bezier[bezierMore_B];  bezier[bezierMore_B] =  bezier[bezierMore_A];
			bezier[bezierGainL_C] = bezier[bezierGainL_B]; bezier[bezierGainL_B] = bezier[bezierGainL_A];
			bezier[bezierGainR_C] = bezier[bezierGainR_B]; bezier[bezierGainR_B] = bezier[bezierGainR_A];
			//one of these bucket brigade lines for every smoothed control
			//begin smoothed control calculations	
			
			bezier[bezierRetroB_A] = pow(HIP*0.5,2.0)/overallscale;
			//RetroBass
			bezier[bezierHigh_A] = HIG;
			bezier[bezierHighF_A] = (pow(HIF+0.618,2.0))/overallscale;
			bezier[bezierHighQ_A] = 0.51-(HIQ*((bezier[bezierHigh_A]*0.125)+0.875)*0.5);
			if (bezier[bezierHigh_A] > 0.0) bezier[bezierHigh_A] = sqrt((pow(bezier[bezierHigh_A],3.0)/bezier[bezierHighF_A])/bezier[bezierHighQ_A]);
			if (oversample) bezier[bezierHighF_A] *= 0.5;
			bezier[bezierHmid_A] = HMG;
			bezier[bezierMidF_A] = ((pow(HMF+0.1,3.0))*0.07)/overallscale;
			bezier[bezierMidQ_A] = 0.251-(HMQ*((bezier[bezierHmid_A]*0.125)+0.875)*0.25);
			if (bezier[bezierHmid_A] > 0.0) bezier[bezierHmid_A] = sqrt((pow(bezier[bezierHmid_A],3.0)/bezier[bezierMidF_A])/bezier[bezierMidQ_A]);
			bezier[bezierLow_A] = LSG;
			bezier[bezierLowF_A] = (pow(LSF+0.25,4.0)*0.00015)/overallscale;
			bezier[bezierLowQ_A] = 0.1251-(LSQ*((bezier[bezierLow_A]*0.125)+0.875)*0.125);
			if (bezier[bezierLow_A] > 0.0) bezier[bezierLow_A] = sqrt((pow(bezier[bezierLow_A],3.0)/bezier[bezierLowF_A])/bezier[bezierLowQ_A]);
			bezier[bezierMbpPad_A] = 1.0/fmin(1.0+bezier[bezierHigh_A]+bezier[bezierHmid_A]+bezier[bezierLow_A],1.0);
			//MidBump EQs
			bezier[bezierThresh_A] = pow(RAT+0.6180339887498949,2.0)*1.6180339887498949;
			bezier[bezierRatio_A] = pow(1.0-RAT,1.6180339887498949);
			//Dynamics3
			bezier[bezierMore_A] = MOR*10.0;
			//TapeHack
			double gain = pow(FAD,2.0)*1.414213562373094; //Pan will pad this
			bezier[bezierGainL_A] = gain*sin(M_PI_2-(PAN*M_PI_2));
			bezier[bezierGainR_A] = gain*sin(PAN*M_PI_2);
			//Fader and Pan
			//end expensive control calculations
		} 
		const double lerp = bezier[bezier_cycle]; //with this many controls we'll make temp variables
		const double La = (1.0-lerp)*(1.0-lerp); const double Lb = 2.0*(1.0-lerp)*lerp; const double Lc = lerp*lerp;
		//if newest update does not equal current state, THEN run bezier smoothing
		if (bezier[bezierRetroB] != bezier[bezierRetroB_A]) bezier[bezierRetroB] = (bezier[bezierRetroB_B] + (bezier[bezierRetroB_C]*La) + (bezier[bezierRetroB_B]*Lb) + (bezier[bezierRetroB_A]*Lc))*0.5;
		if (bezier[bezierHigh] != bezier[bezierHigh_A]) bezier[bezierHigh] = (bezier[bezierHigh_B] + (bezier[bezierHigh_C]*La) + (bezier[bezierHigh_B]*Lb) + (bezier[bezierHigh_A]*Lc))*0.5;
		if (bezier[bezierHmid] != bezier[bezierHmid_A]) bezier[bezierHmid] = (bezier[bezierHmid_B] + (bezier[bezierHmid_C]*La) + (bezier[bezierHmid_B]*Lb) + (bezier[bezierHmid_A]*Lc))*0.5;
		if (bezier[bezierLow] != bezier[bezierLow_A]) bezier[bezierLow] = (bezier[bezierLow_B] + (bezier[bezierLow_C]*La) + (bezier[bezierLow_B]*Lb) + (bezier[bezierLow_A]*Lc))*0.5;
		if (bezier[bezierMbpPad] != bezier[bezierMbpPad_A]) bezier[bezierMbpPad] = (bezier[bezierMbpPad_B] + (bezier[bezierMbpPad_C]*La) + (bezier[bezierMbpPad_B]*Lb) + (bezier[bezierMbpPad_A]*Lc))*0.5;
		if (bezier[bezierHighF] != bezier[bezierHighF_A]) bezier[bezierHighF] = (bezier[bezierHighF_B] + (bezier[bezierHighF_C]*La) + (bezier[bezierHighF_B]*Lb) + (bezier[bezierHighF_A]*Lc))*0.5;
		if (bezier[bezierMidF] != bezier[bezierMidF_A]) bezier[bezierMidF] = (bezier[bezierMidF_B] + (bezier[bezierMidF_C]*La) + (bezier[bezierMidF_B]*Lb) + (bezier[bezierMidF_A]*Lc))*0.5;
		if (bezier[bezierLowF] != bezier[bezierLowF_A]) bezier[bezierLowF] = (bezier[bezierLowF_B] + (bezier[bezierLowF_C]*La) + (bezier[bezierLowF_B]*Lb) + (bezier[bezierLowF_A]*Lc))*0.5;
		if (bezier[bezierHighQ] != bezier[bezierHighQ_A]) bezier[bezierHighQ] = (bezier[bezierHighQ_B] + (bezier[bezierHighQ_C]*La) + (bezier[bezierHighQ_B]*Lb) + (bezier[bezierHighQ_A]*Lc))*0.5;
		if (bezier[bezierMidQ] != bezier[bezierMidQ_A]) bezier[bezierMidQ] = (bezier[bezierMidQ_B] + (bezier[bezierMidQ_C]*La) + (bezier[bezierMidQ_B]*Lb) + (bezier[bezierMidQ_A]*Lc))*0.5;
		if (bezier[bezierLowQ] != bezier[bezierLowQ_A]) bezier[bezierLowQ] = (bezier[bezierLowQ_B] + (bezier[bezierLowQ_C]*La) + (bezier[bezierLowQ_B]*Lb) + (bezier[bezierLowQ_A]*Lc))*0.5;
		if (bezier[bezierThresh] != bezier[bezierThresh_A]) bezier[bezierThresh] = (bezier[bezierThresh_B] + (bezier[bezierThresh_C]*La) + (bezier[bezierThresh_B]*Lb) + (bezier[bezierThresh_A]*Lc))*0.5;
		if (bezier[bezierRatio] != bezier[bezierRatio_A]) bezier[bezierRatio] = (bezier[bezierRatio_B] + (bezier[bezierRatio_C]*La) + (bezier[bezierRatio_B]*Lb) + (bezier[bezierRatio_A]*Lc))*0.5;
		if (bezier[bezierMore] != bezier[bezierMore_A]) bezier[bezierMore] = (bezier[bezierMore_B] + (bezier[bezierMore_C]*La) + (bezier[bezierMore_B]*Lb) + (bezier[bezierMore_A]*Lc))*0.5;
		if (bezier[bezierGainL] != bezier[bezierGainL_A]) bezier[bezierGainL] = (bezier[bezierGainL_B] + (bezier[bezierGainL_C]*La) + (bezier[bezierGainL_B]*Lb) + (bezier[bezierGainL_A]*Lc))*0.5;
		if (bezier[bezierGainR] != bezier[bezierGainR_A]) bezier[bezierGainR] = (bezier[bezierGainR_B] + (bezier[bezierGainR_C]*La) + (bezier[bezierGainR_B]*Lb) + (bezier[bezierGainR_A]*Lc))*0.5;
		//end Bezier control smoothing engine
		
		//begin RetroBass
		rbSampleL = (rbSampleL * (1.0-bezier[bezierRetroB]))+(inputSampleL*bezier[bezierRetroB]);
		if (fabs(rbSampleL)>1.18e-37) {
			bip_delta = inputSampleL; //delta can be just local and re-used
			inputSampleL *= rbSampleL*0.96;
			inputSampleL = ((inputSampleL*inputSampleL) * -0.166666666666666)*(inputSampleL*inputSampleL) + inputSampleL;
			inputSampleL /= rbSampleL*0.96;
			bip[bip_drbLA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_drbLB] = bip[bip_prbLA]-bip[bip_drbLA]; bip[bip_prbLA] = bip[bip_drbLA];//velocity
			bip[bip_drbLC] = bip[bip_prbLB]-bip[bip_drbLB]; bip[bip_prbLB] = bip[bip_drbLB];//acceleration
			bip[bip_drbLD] = bip[bip_prbLC]-bip[bip_drbLC]; bip[bip_prbLC] = bip[bip_drbLC];//jerk
			double bip_drbE = bip[bip_prbLD]-bip[bip_drbLD]; bip[bip_prbLD] = bip[bip_drbLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_drbLC])*0.0618)+(fabs(bip[bip_drbLD])*-0.05982)+(fabs(bip_drbE)*0.0206));
		}
		inputSampleL -= rbSampleL*0.92;
		rbSampleR = (rbSampleR * (1.0-bezier[bezierRetroB]))+(inputSampleR*bezier[bezierRetroB]);
		if (fabs(rbSampleR)>1.18e-37) {
			bip_delta = inputSampleR; //delta can be just local and re-used
			inputSampleR *= rbSampleR*0.96;
			inputSampleR = ((inputSampleR*inputSampleR) * -0.166666666666666)*(inputSampleR*inputSampleR) + inputSampleR;
			inputSampleR /= rbSampleR*0.96;
			bip[bip_drbRA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
			bip[bip_drbRB] = bip[bip_prbRA]-bip[bip_drbRA]; bip[bip_prbRA] = bip[bip_drbRA];//velocity
			bip[bip_drbRC] = bip[bip_prbRB]-bip[bip_drbRB]; bip[bip_prbRB] = bip[bip_drbRB];//acceleration
			bip[bip_drbRD] = bip[bip_prbRC]-bip[bip_drbRC]; bip[bip_prbRC] = bip[bip_drbRC];//jerk
			double bip_drbE = bip[bip_prbRD]-bip[bip_drbRD]; bip[bip_prbRD] = bip[bip_drbRD];//snap
			inputSampleR *= (1.0+(fabs(bip[bip_drbRC])*0.0618)+(fabs(bip[bip_drbRD])*-0.05982)+(fabs(bip_drbE)*0.0206));
		}
		inputSampleR -= rbSampleR*0.92;
		//end RetroBass
		
		//begin Trim
		if (bezier[bezierMore] != 1.0) {inputSampleL *= bezier[bezierMore]; inputSampleR *= bezier[bezierMore];}
		//end Trim
		
		//begin Dynamics4
		double dryCompL = inputSampleL;
		double dryCompR = inputSampleR;
		inputSampleL *= (bezComp[bez_comp]/bezier[bezierThresh]);
		inputSampleR *= (bezComp[bez_comp]/bezier[bezierThresh]);
		double ctrl = fmin(highestSample*bezier[bezierMore],sqrt(bezier[bezierThresh])*bezComp[bez_comp]*0.6180339887498949);
		bezComp[bez_min] = fmax(bezComp[bez_min]-sloRez,ctrl);
		bezComp[bez_Ctrl] += (bezComp[bez_min] * bezRez);
		bezComp[bez_cycle] += bezRez;
		if (bezComp[bez_cycle] > bezTrim) {bezComp[bez_cycle] = 0.0;
			bezComp[bez_C] = bezComp[bez_B]; bezComp[bez_B] = bezComp[bez_A];
			bezComp[bez_A] = bezComp[bez_Ctrl]; bezComp[bez_Ctrl] = 0.0;}
		double X = bezComp[bez_cycle];
		bezComp[bez_comp] = bezComp[bez_B]+(bezComp[bez_C]*(1.0-X)*(1.0-X))+(bezComp[bez_B]*2.0*(1.0-X)*X)+(bezComp[bez_A]*X*X);
		bezComp[bez_comp] = ((1.0-(fmin(bezComp[bez_comp],0.9999))));
		inputSampleL = inputSampleL*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
		inputSampleL += dryCompL*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
		inputSampleR = inputSampleR*(1.0-bezier[bezierRatio])*bezComp[bez_comp]*bezier[bezierThresh];
		inputSampleR += dryCompR*bezier[bezierRatio]*(1.0-(bezComp[bez_comp]*(1.0-bezier[bezierRatio])));
		//end Dynamics4
		
		//begin TapeHack
		inputSampleL *= bezier[bezierMore];
		bip_delta = inputSampleL; //delta can be just local and re-used
		inputSampleL = fmax(fmin(inputSampleL,2.305929007734908),-2.305929007734908);
		double addtwo = inputSampleL * inputSampleL;
		double empower = inputSampleL * addtwo; // inputSample to the third power
		inputSampleL -= (empower / 6.0);
		empower *= addtwo; // to the fifth power
		inputSampleL += (empower / 69.0);
		empower *= addtwo; //seventh
		inputSampleL -= (empower / 2530.08);
		empower *= addtwo; //ninth
		inputSampleL += (empower / 224985.6);
		empower *= addtwo; //eleventh
		inputSampleL -= (empower / 9979200.0f);
		//this is a degenerate form of a Taylor Series to approximate sin()
		bip[bip_dvAA] = bip_delta - inputSampleL; // these are derivatives: raw clip is position
		bip[bip_dvAB] = bip[bip_pvAA]-bip[bip_dvAA]; bip[bip_pvAA] = bip[bip_dvAA];//velocity
		bip[bip_dvAC] = bip[bip_pvAB]-bip[bip_dvAB]; bip[bip_pvAB] = bip[bip_dvAB];//acceleration
		bip[bip_dvAD] = bip[bip_pvAC]-bip[bip_dvAC]; bip[bip_pvAC] = bip[bip_dvAC];//jerk
		double bip_dvE = bip[bip_pvAD]-bip[bip_dvAD]; bip[bip_pvAD] = bip[bip_dvAD];//snap
		inputSampleL *= (1.0+(fabs(bip[bip_dvAC])*0.0618)+(fabs(bip[bip_dvAD])*-0.05982)+(fabs(bip_dvE)*0.0206));
		
		inputSampleR *= bezier[bezierMore];
		bip_delta = inputSampleR; //delta can be just local and re-used
		inputSampleR = fmax(fmin(inputSampleR,2.305929007734908),-2.305929007734908);
		addtwo = inputSampleR * inputSampleR;
		empower = inputSampleR * addtwo; // inputSample to the third power
		inputSampleR -= (empower / 6.0);
		empower *= addtwo; // to the fifth power
		inputSampleR += (empower / 69.0);
		empower *= addtwo; //seventh
		inputSampleR -= (empower / 2530.08);
		empower *= addtwo; //ninth
		inputSampleR += (empower / 224985.6);
		empower *= addtwo; //eleventh
		inputSampleR -= (empower / 9979200.0f);
		//this is a degenerate form of a Taylor Series to approximate sin()
		bip[bip_dvBA] = bip_delta - inputSampleR; // these are derivatives: raw clip is position
		bip[bip_dvBB] = bip[bip_pvBA]-bip[bip_dvBA]; bip[bip_pvBA] = bip[bip_dvBA];//velocity
		bip[bip_dvBC] = bip[bip_pvBB]-bip[bip_dvBB]; bip[bip_pvBB] = bip[bip_dvBB];//acceleration
		bip[bip_dvBD] = bip[bip_pvBC]-bip[bip_dvBC]; bip[bip_pvBC] = bip[bip_dvBC];//jerk
		bip_dvE = bip[bip_pvBD]-bip[bip_dvBD]; bip[bip_pvBD] = bip[bip_dvBD];//snap
		inputSampleR *= (1.0+(fabs(bip[bip_dvBC])*0.0618)+(fabs(bip[bip_dvBD])*-0.05982)+(fabs(bip_dvE)*0.0206));
		//end TapeHack
		
		//begin MidBump
		double mbpSample = inputSampleL; //we need a clean reference
		inputSampleL *= bezier[bezierMbpPad];
		if (oversample) {
			mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
			mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
			mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
			mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
			mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
			mbp[mbp_highLastL] = mbpSample;
		}
		mbp[mbp_highNL] = bezier[bezierHighF]*mbp[mbp_highOL] + mbp[mbp_highNL];
		mbp[mbp_highOL] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNL]-(bezier[bezierHighQ]*mbp[mbp_highOL]) + mbp[mbp_highOL];
		mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
		mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
		mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
		inputSampleL = mbp[mbp_highCL]*bezier[bezierHigh] + inputSampleL;
		mbp[mbp_midNL] = bezier[bezierMidF]*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
		mbp[mbp_midOL] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNL]-(bezier[bezierMidQ]*mbp[mbp_midOL]) + mbp[mbp_midOL];
		mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
		mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
		mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
		mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
		inputSampleL = mbp[mbp_midDL]*bezier[bezierHmid] + inputSampleL;
		mbp[mbp_lowNL] = bezier[bezierLowF]*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
		mbp[mbp_lowOL] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNL]-(bezier[bezierLowQ]*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
		mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
		mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
		mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
		mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
		mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
		inputSampleL = mbp[mbp_lowEL]*bezier[bezierLow] + inputSampleL;
		
		mbpSample = inputSampleR; //we need a clean reference
		inputSampleR *= bezier[bezierMbpPad];
		if (oversample) {
			mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
			mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*(mbp[mbp_highLastR]+mbpSample)*0.5)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
			mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
			mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
			mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
			mbp[mbp_highLastR] = mbpSample;
		}
		mbp[mbp_highNR] = bezier[bezierHighF]*mbp[mbp_highOR] + mbp[mbp_highNR];
		mbp[mbp_highOR] = bezier[bezierHighF]*(bezier[bezierHighQ]*mbpSample)-mbp[mbp_highNR]-(bezier[bezierHighQ]*mbp[mbp_highOR]) + mbp[mbp_highOR];
		mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
		mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
		mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
		inputSampleR = mbp[mbp_highCR]*bezier[bezierHigh] + inputSampleR;
		mbp[mbp_midNR] = bezier[bezierMidF]*mbp[mbp_midOR] + mbp[mbp_midNR]; //mid peak
		mbp[mbp_midOR] = bezier[bezierMidF]*(bezier[bezierMidQ]*mbpSample)-mbp[mbp_midNR]-(bezier[bezierMidQ]*mbp[mbp_midOR]) + mbp[mbp_midOR];
		mbp[mbp_midAR] = 0.5*mbp[mbp_midAR] + mbp[mbp_midOR];
		mbp[mbp_midBR] = 0.5*mbp[mbp_midBR] + mbp[mbp_midAR];
		mbp[mbp_midCR] = 0.5*mbp[mbp_midCR] + mbp[mbp_midBR];
		mbp[mbp_midDR] = 0.5*mbp[mbp_midDR] + mbp[mbp_midCR];
		inputSampleR = mbp[mbp_midDR]*bezier[bezierHmid] + inputSampleR;
		mbp[mbp_lowNR] = bezier[bezierLowF]*mbp[mbp_lowOR] + mbp[mbp_lowNR]; //low peak
		mbp[mbp_lowOR] = bezier[bezierLowF]*(bezier[bezierLowQ]*mbpSample)-mbp[mbp_lowNR]-(bezier[bezierLowQ]*mbp[mbp_lowOR]) + mbp[mbp_lowOR];
		mbp[mbp_lowAR] = 0.5*mbp[mbp_lowAR] + mbp[mbp_lowOR];
		mbp[mbp_lowBR] = 0.5*mbp[mbp_lowBR] + mbp[mbp_lowAR];
		mbp[mbp_lowCR] = 0.5*mbp[mbp_lowCR] + mbp[mbp_lowBR];
		mbp[mbp_lowDR] = 0.5*mbp[mbp_lowDR] + mbp[mbp_lowCR];
		mbp[mbp_lowER] = 0.5*mbp[mbp_lowER] + mbp[mbp_lowDR];
		inputSampleR = mbp[mbp_lowER]*bezier[bezierLow] + inputSampleR;
		//end MidBump
		
		inputSampleL *= bezier[bezierGainL];
		inputSampleR *= bezier[bezierGainR];
		//applies pan section, and smoothed fader gain
		
        if (pluginMode <= 0.5) {
            double dryL = inputSampleL;
            if (inputSampleL > 1.0) inputSampleL = 1.0;
            else if (inputSampleL > 0.0) inputSampleL = -expm1((log1p(-inputSampleL) * 1.618033988749895));
            if (inputSampleL < -1.0) inputSampleL = -1.0;
            else if (inputSampleL < 0.0) inputSampleL = expm1((log1p(inputSampleL) * 1.618033988749895));
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
            if (inputSampleR > 1.0) inputSampleR = 1.0;
            else if (inputSampleR > 0.0) inputSampleR = -expm1((log1p(-inputSampleR) * 1.618033988749895));
            if (inputSampleR < -1.0) inputSampleR = -1.0;
            else if (inputSampleR < 0.0) inputSampleR = expm1((log1p(inputSampleR) * 1.618033988749895));
			bip[bip_dvRA] = dryR - inputSampleR; // these are derivatives: raw clip is position
			bip[bip_dvRB] = bip[bip_pvRA]-bip[bip_dvRA]; bip[bip_pvRA] = bip[bip_dvRA];//velocity
			bip[bip_dvRC] = bip[bip_pvRB]-bip[bip_dvRB]; bip[bip_pvRB] = bip[bip_dvRB];//acceleration
			bip[bip_dvRD] = bip[bip_pvRC]-bip[bip_dvRC]; bip[bip_pvRC] = bip[bip_dvRC];//jerk
			bip_dvE = bip[bip_pvRD]-bip[bip_dvRD]; bip[bip_pvRD] = bip[bip_dvRD];//snap
			inputSampleR *= (1.0+(fabs(bip[bip_dvRC])*0.0618)+(fabs(bip[bip_dvRD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            if (pluginMode > 0.0f) {
                inputSampleL = (inputSampleL*(1.0-(pluginMode*2.0)))+(dryL*(pluginMode*2.0));
                inputSampleR = (inputSampleR*(1.0-(pluginMode*2.0)))+(dryR*(pluginMode*2.0));
            }
        } //engage pluginMode, channel version
		
		//begin 64 bit stereo floating point dither
		//int expon; frexp((double)inputSampleL, &expon);
		fpdL ^= fpdL << 13; fpdL ^= fpdL >> 17; fpdL ^= fpdL << 5;
		//inputSampleL += ((double(fpdL)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
		//frexp((double)inputSampleR, &expon);
		fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;
		if (fpdL-fpdR < 1073741824 || fpdR-fpdL < 1073741824) {
			fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;}
		//inputSampleR += ((double(fpdR)-uint32_t(0x7fffffff)) * 3.553e-44l  * pow(2,expon+62));
		//end 64 bit stereo floating point dither
		
		*out1 = inputSampleL;
		*out2 = inputSampleR;

		in1++;
		in2++;
		out1++;
		out2++;
    }
}
