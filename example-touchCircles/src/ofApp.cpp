#include "ofApp.h"


//--------------------------------------------------------------
void ofApp::setup(){
	// Visual setup
	ofBackground(0);
	ofSetFrameRate(60);
	ofHideCursor();
	
	// Enable the ofMultitouch addon
	ofxMultitouch::EnableTouch();
	
#ifdef TARGET_WIN32
	// Add touch listeners
	ofAddListener(ofxMultitouch::touchDown, this, &ofApp::touchDown);
	ofAddListener(ofxMultitouch::touchMoved, this, &ofApp::touchMoved);
	ofAddListener(ofxMultitouch::touchUp, this, &ofApp::touchUp);
#endif 
}

//--------------------------------------------------------------
void ofApp::update(){

}

//--------------------------------------------------------------
void ofApp::draw(){
	// Display frame rate
	// ofDrawBitmapString(ofToString(roundf(ofGetFrameRate())), 100, 100);

	// Draw circles
	ofSetColor(255, 255, 255, 150);
	for (const auto& touch : touches) {
		ofDrawCircle(touch.x, touch.y, 40);
	}

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	if (key =='f') ofToggleFullscreen();
	if (key == 'q') ofExit();
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

//--------------------------------------------------------------
void ofApp::touchDown(ofTouchEventArgs & touch) {
	// Add a new circle for this new touch
	touches.push_back(touch);
}

//--------------------------------------------------------------
void ofApp::touchMoved(ofTouchEventArgs & touch) {
	// Move the corresponding circle
	for (auto& existingTouch : touches) {
		if (existingTouch.id == touch.id) {
			existingTouch = touch;
			break;
		}
	}
}

//--------------------------------------------------------------
void ofApp::touchUp(ofTouchEventArgs & touch) {
	// Remove the corresponding circle
	touches.remove_if([&](const ofTouchEventArgs& existingTouch) {
		return existingTouch.id == touch.id;
	});
}

void ofApp::exit(){
	// Disable the ofMultitouch addon
	ofxMultitouch::DisableTouch();
}
