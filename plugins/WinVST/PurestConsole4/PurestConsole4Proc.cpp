/* ========================================
 *  PurestConsole4 - PurestConsole4.h
 *  Copyright (c) airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __PurestConsole4_H
#include "PurestConsole4.h"
#endif

void PurestConsole4::processReplacing(float **inputs, float **outputs, VstInt32 sampleFrames) 
{
    float* in1  =  inputs[0];
    float* in2  =  inputs[1];
    float* out1 = outputs[0];
    float* out2 = outputs[1];

	double overallscale = 1.0;
	overallscale /= 44100.0;
	overallscale *= getSampleRate();
	
	double bezierRez = fmax(pow((1.0-SMO)*0.25,3.0)/overallscale,0.00001); 
	int stepped = 999999; if (bezierRez > 0.000001) stepped = (int)(1.0/bezierRez); bezierRez = 0.99999999/stepped;
	double bezierTrim = 1.0-(bezierRez*((double)stepped/(stepped+1.0)));
	//manages the overall Bezier control smoothing system plugin-wide and feed all controls
	//into bezier[] as just 0-1 values, unprocessed. do it IN the control smoothing engine
	double pluginMode = MDE;
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		
		if (pluginMode > 0.5) {
            double dryL = inputSampleL;
			inputSampleL = fmax(fmin(inputSampleL,1.1),-1.1); //buss
			long double X = inputSampleL; X *= X; //long double for even
			long double temp = inputSampleL * X; //the initial multiplies
			inputSampleL += temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleL += temp*0.075; temp *= X;
			inputSampleL += temp*0.04464285714285714285714285714285714; temp *= X;
			inputSampleL += temp*0.03038194444444444444444444444444444; temp *= X;
			inputSampleL += temp*0.02237215909090909090909090909090909; temp *= X;
			inputSampleL += temp*0.01735276442307692307692307692307692; temp *= X;
			inputSampleL += temp*0.01396484375; temp *= X;
			inputSampleL += temp*0.01155180089613970588235294117647058; temp *= X;
			inputSampleL += temp*0.00976160952919407894736842105263157; temp *= X;
			inputSampleL += temp*0.00839033580961681547619047619047619;
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
			inputSampleR = fmax(fmin(inputSampleR,1.1),-1.1);
			X = inputSampleR; X *= X; //long double for even
			temp = inputSampleR * X; //the initial multiplies
			inputSampleR += temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleR += temp*0.075; temp *= X;
			inputSampleR += temp*0.04464285714285714285714285714285714; temp *= X;
			inputSampleR += temp*0.03038194444444444444444444444444444; temp *= X;
			inputSampleR += temp*0.02237215909090909090909090909090909; temp *= X;
			inputSampleR += temp*0.01735276442307692307692307692307692; temp *= X;
			inputSampleR += temp*0.01396484375; temp *= X;
			inputSampleR += temp*0.01155180089613970588235294117647058; temp *= X;
			inputSampleR += temp*0.00976160952919407894736842105263157; temp *= X;
			inputSampleR += temp*0.00839033580961681547619047619047619;
			//retain mantissa of a long double increasing power function
			//long double probably doesn't handle more than 36 digits or so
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
			bezier[bezierGainL_C] = bezier[bezierGainL_B]; bezier[bezierGainL_B] = bezier[bezierGainL_A];
			bezier[bezierGainR_C] = bezier[bezierGainR_B]; bezier[bezierGainR_B] = bezier[bezierGainR_A];
			//one of these bucket brigade lines for every smoothed control
			//begin expensive control calculations
			double gain = FAD*1.414213562373094; //Pan will pad this
			bezier[bezierGainL_A] = gain*sin(M_PI_2-(PAN*M_PI_2));
			bezier[bezierGainR_A] = gain*sin(PAN*M_PI_2);
			//end expensive control calculations
		} double lerp = bezier[bezier_cycle];
		if (bezier[bezierGainL_Out] != bezier[bezierGainL_A]) bezier[bezierGainL_Out] = (bezier[bezierGainL_B]+(bezier[bezierGainL_C]*(1.0-lerp)*(1.0-lerp))+(bezier[bezierGainL_B]*2.0*(1.0-lerp)*lerp)+(bezier[bezierGainL_A]*lerp*lerp))*0.5;
		if (bezier[bezierGainR_Out] != bezier[bezierGainR_A]) bezier[bezierGainR_Out] = (bezier[bezierGainR_B]+(bezier[bezierGainR_C]*(1.0-lerp)*(1.0-lerp))+(bezier[bezierGainR_B]*2.0*(1.0-lerp)*lerp)+(bezier[bezierGainR_A]*lerp*lerp))*0.5;
		//end Bezier control smoothing engine
		
		inputSampleL *= bezier[bezierGainL_Out];
		inputSampleR *= bezier[bezierGainR_Out];
		
        if (pluginMode <= 0.5) {
            double dryL = inputSampleL;
			inputSampleL = fmax(fmin(inputSampleL,M_PI_2),-M_PI_2); //channel
			long double X = inputSampleL; X *= X; //long double for even
			long double temp = inputSampleL * X; //the initial multiplies
			inputSampleL -= temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleL += temp*0.00833333333333333333333333333333333; temp *= X;
			inputSampleL -= temp*0.00019841269841269841269841269841269; temp *= X;
			inputSampleL += temp*0.00000275573192239858906525573192239; temp *= X;
			inputSampleL -= temp*0.00000002505210838544171877521083854; temp *= X;
			inputSampleL += temp*0.00000000016059043836821614599392377; temp *= X;
			inputSampleL -= temp*0.00000000000076471637318198164759011; temp *= X;
			inputSampleL += temp*0.00000000000000281145725434552076319; temp *= X;
			inputSampleL -= temp*0.00000000000000000822063524662432971; temp *= X;
			inputSampleL += temp*0.00000000000000000001957294106339126;
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
			inputSampleR = fmax(fmin(inputSampleR,M_PI_2),-M_PI_2);
			X = inputSampleR; X *= X; //long double for even
			temp = inputSampleR * X; //the initial multiplies
			inputSampleR -= temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleR += temp*0.00833333333333333333333333333333333; temp *= X;
			inputSampleR -= temp*0.00019841269841269841269841269841269; temp *= X;
			inputSampleR += temp*0.00000275573192239858906525573192239; temp *= X;
			inputSampleR -= temp*0.00000002505210838544171877521083854; temp *= X;
			inputSampleR += temp*0.00000000016059043836821614599392377; temp *= X;
			inputSampleR -= temp*0.00000000000076471637318198164759011; temp *= X;
			inputSampleR += temp*0.00000000000000281145725434552076319; temp *= X;
			inputSampleR -= temp*0.00000000000000000822063524662432971; temp *= X;
			inputSampleR += temp*0.00000000000000000001957294106339126;
			//retain mantissa of a long double increasing power function
			//long double probably doesn't handle more than 36 digits or so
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

void PurestConsole4::processDoubleReplacing(double **inputs, double **outputs, VstInt32 sampleFrames) 
{
    double* in1  =  inputs[0];
    double* in2  =  inputs[1];
    double* out1 = outputs[0];
    double* out2 = outputs[1];

	double overallscale = 1.0;
	overallscale /= 44100.0;
	overallscale *= getSampleRate();
	
	double bezierRez = fmax(pow((1.0-SMO)*0.25,3.0)/overallscale,0.00001); 
	int stepped = 999999; if (bezierRez > 0.000001) stepped = (int)(1.0/bezierRez); bezierRez = 0.99999999/stepped;
	double bezierTrim = 1.0-(bezierRez*((double)stepped/(stepped+1.0)));
	//manages the overall Bezier control smoothing system plugin-wide and feed all controls
	//into bezier[] as just 0-1 values, unprocessed. do it IN the control smoothing engine
	double pluginMode = MDE;
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		
		if (pluginMode > 0.5) {
            double dryL = inputSampleL;
			inputSampleL = fmax(fmin(inputSampleL,1.1),-1.1); //buss
			long double X = inputSampleL; X *= X; //long double for even
			long double temp = inputSampleL * X; //the initial multiplies
			inputSampleL += temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleL += temp*0.075; temp *= X;
			inputSampleL += temp*0.04464285714285714285714285714285714; temp *= X;
			inputSampleL += temp*0.03038194444444444444444444444444444; temp *= X;
			inputSampleL += temp*0.02237215909090909090909090909090909; temp *= X;
			inputSampleL += temp*0.01735276442307692307692307692307692; temp *= X;
			inputSampleL += temp*0.01396484375; temp *= X;
			inputSampleL += temp*0.01155180089613970588235294117647058; temp *= X;
			inputSampleL += temp*0.00976160952919407894736842105263157; temp *= X;
			inputSampleL += temp*0.00839033580961681547619047619047619;
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
			inputSampleR = fmax(fmin(inputSampleR,1.1),-1.1);
			X = inputSampleR; X *= X; //long double for even
			temp = inputSampleR * X; //the initial multiplies
			inputSampleR += temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleR += temp*0.075; temp *= X;
			inputSampleR += temp*0.04464285714285714285714285714285714; temp *= X;
			inputSampleR += temp*0.03038194444444444444444444444444444; temp *= X;
			inputSampleR += temp*0.02237215909090909090909090909090909; temp *= X;
			inputSampleR += temp*0.01735276442307692307692307692307692; temp *= X;
			inputSampleR += temp*0.01396484375; temp *= X;
			inputSampleR += temp*0.01155180089613970588235294117647058; temp *= X;
			inputSampleR += temp*0.00976160952919407894736842105263157; temp *= X;
			inputSampleR += temp*0.00839033580961681547619047619047619;
			//retain mantissa of a long double increasing power function
			//long double probably doesn't handle more than 36 digits or so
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
			bezier[bezierGainL_C] = bezier[bezierGainL_B]; bezier[bezierGainL_B] = bezier[bezierGainL_A];
			bezier[bezierGainR_C] = bezier[bezierGainR_B]; bezier[bezierGainR_B] = bezier[bezierGainR_A];
			//one of these bucket brigade lines for every smoothed control
			//begin expensive control calculations
			double gain = FAD*1.414213562373094; //Pan will pad this
			bezier[bezierGainL_A] = gain*sin(M_PI_2-(PAN*M_PI_2));
			bezier[bezierGainR_A] = gain*sin(PAN*M_PI_2);
			//end expensive control calculations
		} double lerp = bezier[bezier_cycle];
		if (bezier[bezierGainL_Out] != bezier[bezierGainL_A]) bezier[bezierGainL_Out] = (bezier[bezierGainL_B]+(bezier[bezierGainL_C]*(1.0-lerp)*(1.0-lerp))+(bezier[bezierGainL_B]*2.0*(1.0-lerp)*lerp)+(bezier[bezierGainL_A]*lerp*lerp))*0.5;
		if (bezier[bezierGainR_Out] != bezier[bezierGainR_A]) bezier[bezierGainR_Out] = (bezier[bezierGainR_B]+(bezier[bezierGainR_C]*(1.0-lerp)*(1.0-lerp))+(bezier[bezierGainR_B]*2.0*(1.0-lerp)*lerp)+(bezier[bezierGainR_A]*lerp*lerp))*0.5;
		//end Bezier control smoothing engine
		
		inputSampleL *= bezier[bezierGainL_Out];
		inputSampleR *= bezier[bezierGainR_Out];
		
        if (pluginMode <= 0.5) {
            double dryL = inputSampleL;
			inputSampleL = fmax(fmin(inputSampleL,M_PI_2),-M_PI_2); //channel
			long double X = inputSampleL; X *= X; //long double for even
			long double temp = inputSampleL * X; //the initial multiplies
			inputSampleL -= temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleL += temp*0.00833333333333333333333333333333333; temp *= X;
			inputSampleL -= temp*0.00019841269841269841269841269841269; temp *= X;
			inputSampleL += temp*0.00000275573192239858906525573192239; temp *= X;
			inputSampleL -= temp*0.00000002505210838544171877521083854; temp *= X;
			inputSampleL += temp*0.00000000016059043836821614599392377; temp *= X;
			inputSampleL -= temp*0.00000000000076471637318198164759011; temp *= X;
			inputSampleL += temp*0.00000000000000281145725434552076319; temp *= X;
			inputSampleL -= temp*0.00000000000000000822063524662432971; temp *= X;
			inputSampleL += temp*0.00000000000000000001957294106339126;
			bip[bip_dvLA] = dryL - inputSampleL; // these are derivatives: raw clip is position
			bip[bip_dvLB] = bip[bip_pvLA]-bip[bip_dvLA]; bip[bip_pvLA] = bip[bip_dvLA];//velocity
			bip[bip_dvLC] = bip[bip_pvLB]-bip[bip_dvLB]; bip[bip_pvLB] = bip[bip_dvLB];//acceleration
			bip[bip_dvLD] = bip[bip_pvLC]-bip[bip_dvLC]; bip[bip_pvLC] = bip[bip_dvLC];//jerk
			double bip_dvE = bip[bip_pvLD]-bip[bip_dvLD]; bip[bip_pvLD] = bip[bip_dvLD];//snap
			inputSampleL *= (1.0+(fabs(bip[bip_dvLC])*0.0618)+(fabs(bip[bip_dvLD])*-0.05982)+(fabs(bip_dvE)*0.0206));
			
            double dryR = inputSampleR;
			inputSampleR = fmax(fmin(inputSampleR,M_PI_2),-M_PI_2);
			X = inputSampleR; X *= X; //long double for even
			temp = inputSampleR * X; //the initial multiplies
			inputSampleR -= temp*0.16666666666666666666666666666666666; temp *= X;
			inputSampleR += temp*0.00833333333333333333333333333333333; temp *= X;
			inputSampleR -= temp*0.00019841269841269841269841269841269; temp *= X;
			inputSampleR += temp*0.00000275573192239858906525573192239; temp *= X;
			inputSampleR -= temp*0.00000002505210838544171877521083854; temp *= X;
			inputSampleR += temp*0.00000000016059043836821614599392377; temp *= X;
			inputSampleR -= temp*0.00000000000076471637318198164759011; temp *= X;
			inputSampleR += temp*0.00000000000000281145725434552076319; temp *= X;
			inputSampleR -= temp*0.00000000000000000822063524662432971; temp *= X;
			inputSampleR += temp*0.00000000000000000001957294106339126;
			//retain mantissa of a long double increasing power function
			//long double probably doesn't handle more than 36 digits or so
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
