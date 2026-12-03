/**
 * @file EncoderClass.cpp
 * @author Leonardo Cavagnis
 * @brief Source file for the encoder module of the Portenta Machine Control.
 */

/* Includes -----------------------------------------------------------------*/
#include "EncoderClass.h"

/* Functions -----------------------------------------------------------------*/
EncoderClass::EncoderClass(PinName enc0_A_pin, PinName enc0_B_pin, PinName enc0_I_pin,bool enable_Enc0,
                           PinName enc1_A_pin, PinName enc1_B_pin, PinName enc1_I_pin,bool enable_Enc1) 
{ 
		enc0_A_pin_=enc0_A_pin;
		enc0_B_pin_=enc0_B_pin;
		enc0_I_pin_=enc0_I_pin;
		if(enable_Enc0)
			createEncoder(0);
		enc1_A_pin_=enc1_A_pin;
		enc1_B_pin_=enc1_B_pin;
		enc1_I_pin_=enc1_I_pin;
		if(enable_Enc1)
			createEncoder(1);
}

EncoderClass::~EncoderClass()
{
	deleteEncoder(0);
	deleteEncoder(1);
}

void EncoderClass::createEncoder(int channel, QEI::Encoding encoding ){
	 switch (channel) {
        case 0:
			if(_enc0)				
				deleteEncoder(channel);
			_enc0= std::make_unique<QEI>(enc0_A_pin_, enc0_B_pin_,enc0_I_pin_,0,encoding);
            break;
        case 1:
			if(_enc1)				
				deleteEncoder(channel);
			_enc1= std::make_unique<QEI>(enc1_A_pin_, enc1_B_pin_,enc1_I_pin_,0,encoding);
            break;      
    }
}
 
 
void EncoderClass::deleteEncoder(int channel){
	 switch (channel) {
        case 0:
			if(_enc0)		
				_enc0.reset();				
				
            break;
        case 1:
			if(_enc1)				
				_enc1.reset();
            break;      
    }
}

void EncoderClass::detachIndexEncoder(int channel){
	switch (channel) {
        case 0:
			if(_enc0)		
				_enc0->detachIndex();				
				
            break;
        case 1:
			if(_enc1)		
				_enc1->detachIndex();			
            break;      
    }
	
}
 
void EncoderClass::attachIndexEncoder(int channel){
	switch (channel) {
        case 0:
			if(!_enc0)	
				createEncoder(channel);
			_enc0->attachIndex();				
				
            break;
        case 1:
			if(!_enc1)	
				createEncoder(channel);
			_enc1->attachIndex();			
            break;      
    }	
}

void EncoderClass::EncoderClass::reset(int channel) {
    switch (channel) {
        case 0:
			if(_enc0)
				_enc0->reset();
            break;
        case 1:
			if(_enc1)
				_enc1->reset();
            break;
        default:
            return;
    }
}

int EncoderClass::getCurrentState(int channel) {
    switch (channel) {
        case 0:
			if(_enc0)
				return _enc0->getCurrentState();
        case 1:
			if(_enc1)
				return _enc1->getCurrentState(); 
    }
	return -1;
}

int EncoderClass::getPulses(int channel) {
    switch (channel) {
        case 0:
			if(_enc0)
				return _enc0->getPulses();
        case 1:
			if(_enc1)
				return _enc1->getPulses();           
    }
	return -1;
}

int EncoderClass::getRevolutions(int channel) {
    switch (channel) {
        case 0:
			if(_enc0)
				return _enc0->getRevolutions();
        case 1:
			if(_enc1)
				return _enc1->getRevolutions();
        default:
            return -1;
    }
}

void EncoderClass::setEncoding(int channel, QEI::Encoding encoding) {
    switch (channel) {
        case 0:
			if(_enc0)
				return _enc0->setEncoding(encoding);
        case 1:
			if(_enc1)
				return _enc1->setEncoding(encoding);
    }
}

EncoderClass MachineControl_Encoders;
/**** END OF FILE ****/