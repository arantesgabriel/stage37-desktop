// Optional WASAPI exercise. Feed the instrument, measure, then silence the output.
struct Probe:AudioIODeviceCallback{
 Stage stage;
 MidiBuffer midi;
 std::atomic<int> calls{0},late{0};
 float maximum=0;
 void audioDeviceAboutToStart(AudioIODevice* d)override{
  midi.ensureSize(4096);
  stage.change(Stride+Power,1);
  stage.prepareToPlay(d->getCurrentSampleRate(),d->getCurrentBufferSizeSamples());
 }
 void audioDeviceStopped()override{stage.releaseResources();}
 void audioDeviceIOCallbackWithContext(const float*const*,int,float*const* out,int count,int n,const AudioIODeviceCallbackContext&)override{
  if(count!=2||!out[0]||!out[1]){for(int i=0;i<count;i++)if(out[i])FloatVectorOperations::clear(out[i],n);return;}
  auto start=Time::getHighResolutionTicks();
  AudioBuffer<float> b(out,2,n);
  int step=calls++%100;
  if(step==0)for(int k:{48,55,60,64,67})midi.addEvent(MidiMessage::noteOn(1,k,(uint8)96),0);
  if(step==65)midi.addEvent(MidiMessage::allNotesOff(1),0);
  stage.processBlock(b,midi);
  maximum=std::max(maximum,b.getMagnitude(0,n));
  b.clear();
  if(Time::highResolutionTicksToSeconds(Time::getHighResolutionTicks()-start)>double(n)/stage.rate.load())++late;
 }
};
int deviceTest(){
 AudioDeviceManager dm;
 for(auto& d:MidiInput::getAvailableDevices())std::cout<<"MIDI "<<d.name<<std::endl;
 for(auto t:dm.getAvailableDeviceTypes())std::cout<<"driver "<<t->getTypeName()<<std::endl;
 auto result=dm.initialise(0,2,nullptr,true);
 if(result.isNotEmpty()){std::cerr<<result;return 1;}
 auto probe=std::make_unique<Probe>();
 for(int attempt=0;attempt<2;attempt++){
  auto* dev=dm.getCurrentAudioDevice();
  CHECK(dev&&dev->isOpen());
  std::cout<<dev->getTypeName()<<" "<<dev->getName()<<" "<<dev->getCurrentSampleRate()<<" Hz "<<dev->getCurrentBufferSizeSamples()<<" frames, output latency reported "<<dev->getOutputLatencyInSamples()<<" frames"<<std::endl;
  probe->calls=0;probe->maximum=0;
  dm.addAudioCallback(probe.get());
  Thread::sleep(6000);
  dm.removeAudioCallback(probe.get());
  std::cout<<"callbacks "<<probe->calls.load()<<" peak before mute "<<probe->maximum<<" late "<<probe->late.load()<<" xruns "<<dev->getXRunCount()<<std::endl;
  CHECK(probe->calls>0&&probe->maximum>0);
  dm.closeAudioDevice();if(!attempt)dm.restartLastAudioDevice();
 }
 return 0;
}
