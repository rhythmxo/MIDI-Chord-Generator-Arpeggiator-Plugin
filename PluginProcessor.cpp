/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
A1StarterAudioProcessor::A1StarterAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

A1StarterAudioProcessor::~A1StarterAudioProcessor()
{
}

//==============================================================================
const juce::String A1StarterAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool A1StarterAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool A1StarterAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool A1StarterAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double A1StarterAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int A1StarterAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int A1StarterAudioProcessor::getCurrentProgram()
{
    return 0;
}

void A1StarterAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String A1StarterAudioProcessor::getProgramName (int index)
{
    return {};
}

void A1StarterAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void A1StarterAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    notes.clear();                          // [1]
    currentNote = 0;                        // [2]
    lastNoteValue = -1;                     // [3]
    time = 0;                               // [4]
    rate = static_cast<float> (sampleRate); // [5]
    arpSpeed = 0.5;
   //std::cout << arpSpeed;
    chordNotes.clear();
    arpPattern.clear();
    mode = 1;           // none
       chordType = 1;      // Major
       direction = 1;      // Ascending
       numOctaves = 1;     // 1 Octave
       durationType = 1;   // Equal
       durationCounter = 0;
    activeChordNotes.clear();
}

void A1StarterAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool A1StarterAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif



void A1StarterAudioProcessor::generateChord(int rootNote)
{
    
    chordNotes.clear();
    chordNotes.add(rootNote);
    
    auto safeNote = [](int note) { return juce::jlimit(0, 127, note); };
    
    if (chordType == 1) // Major
    {
        chordNotes.add(safeNote(rootNote + 4));
        chordNotes.add(safeNote(rootNote + 7));
    }
    else if (chordType == 2) // Minor
    {
        chordNotes.add(safeNote(rootNote + 3));
        chordNotes.add(safeNote(rootNote + 7));
    }
    else if (chordType == 3) // major 7th
    {
        chordNotes.add(safeNote(rootNote + 4));
        chordNotes.add(safeNote(rootNote + 7));
        chordNotes.add(safeNote(rootNote + 11));
    }
    
    
 
}

void A1StarterAudioProcessor::generateArpPattern()
{
    arpPattern.clear();
    
    if (notes.size() == 0)
        return;
    
    // octaves
    for (int octave = 0; octave < numOctaves; ++octave)
    {
        if (direction == 1) // ascending
        {
            for (int i = 0; i < notes.size(); ++i)
            {
                arpPattern.add(notes[i] + (octave * 12));
            }
        }
        else // descending
        {
            for (int i = notes.size() - 1; i >= 0; --i)
            {
                arpPattern.add(notes[i] + (octave * 12));
            }
        }
    }
}

int A1StarterAudioProcessor::getNoteDuration(int noteIndex)
{
    int baseDuration = static_cast<int>(std::ceil(rate * 0.25f * (0.1f + (1.0f - arpSpeed))));
    
    if (durationType == 1) // equal
    {
        return baseDuration;
    }
    else if (durationType == 2) // short-short-long
    {
        int pattern = noteIndex % 3;
        if (pattern == 0 || pattern == 1)
            return baseDuration / 2; // short
        else
            return baseDuration; // long
    }
    else if (durationType == 3) // random
    {
        return baseDuration / 2 + random.nextInt(baseDuration);
    }
    
    return baseDuration;
}



void A1StarterAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    // We use the audio buffer to get timing information
    auto numSamples = buffer.getNumSamples();
    
 
    juce::Array<int> newNotes;
    juce::Array<int> removedNotes;
    
    
    for (const auto metadata : midi)
    {
        const auto msg = metadata.getMessage();
        
        if (msg.isNoteOn())
        {
            if (!notes.contains(msg.getNoteNumber()))
            {
                newNotes.add(msg.getNoteNumber());
            }
            notes.add(msg.getNoteNumber());
        }
        else if (msg.isNoteOff())
        {
            if (notes.contains(msg.getNoteNumber()))
            {
                removedNotes.add(msg.getNoteNumber());
            }
            notes.removeValue(msg.getNoteNumber());
        }
    }
    
    midi.clear();
    
    // mode 1: None
    if (mode == 1)
    {
        for (int note : newNotes)
            midi.addEvent(juce::MidiMessage::noteOn(1, note, (juce::uint8)127), 0);
        for (int note : removedNotes)
            midi.addEvent(juce::MidiMessage::noteOff(1, note), 0);
        return;
    }

    // mode 2: chord or arp
    if (mode == 2)
    {
        //chords
      
        if (notes.isEmpty())
        {
            
            if (lastNoteValue >= 0)
            {
                midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), 0);
                lastNoteValue = -1;
            }
            
       
            for (int note : activeChordNotes)
            {
                midi.addEvent(juce::MidiMessage::noteOff(1, note), 0);
            }
            activeChordNotes.clear();
            chordNotes.clear();
            currentNote = 0;
            time = 0;
            durationCounter = 0;
            return;
        }

        
        if (notes.size() == 1)
        {
          
            if (newNotes.size() > 0 || activeChordNotes.isEmpty())
            {
              
                if (lastNoteValue >= 0)
                {
                    midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), 0);
                    lastNoteValue = -1;
                }
                
               
                for (int note : activeChordNotes)
                {
                    midi.addEvent(juce::MidiMessage::noteOff(1, note), 0);
                }
                
               \
                generateChord(notes[0]);
                activeChordNotes.clear();
                for (int n : chordNotes)
                {
                    int safeNote = juce::jlimit(0, 127, n);
                    midi.addEvent(juce::MidiMessage::noteOn(1, safeNote, (juce::uint8)127), 0);
                    activeChordNotes.add(safeNote);
                }
            }
            return;
        }
        
        // arp
        if (notes.size() > 1)
        {
            
            if (activeChordNotes.size() > 0)
            {
                for (int note : activeChordNotes)
                {
                    midi.addEvent(juce::MidiMessage::noteOff(1, note), 0);
                }
                activeChordNotes.clear();
                chordNotes.clear();
            }
            
            
            if (newNotes.size() > 0 || removedNotes.size() > 0)
            {
                if (lastNoteValue >= 0)
                {
                    midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), 0);
                }
                currentNote = 0;
                time = 0;
                durationCounter = 0;
                lastNoteValue = -1;
            }

           
            arpPattern.clear();
            for (int octave = 0; octave < numOctaves; ++octave)
            {
                if (direction == 1) // Ascending
                {
                    for (int n : notes)
                    {
                        int note = n + 12 * octave;
                        if (note <= 127)
                            arpPattern.add(note);
                    }
                }
                else // Descending
                {
                    for (int i = notes.size() - 1; i >= 0; --i)
                    {
                        int note = notes[i] + 12 * octave;
                        if (note <= 127)
                            arpPattern.add(note);
                    }
                }
            }

            if (arpPattern.isEmpty()) return;

            int noteDuration = getNoteDuration(durationCounter);

            if ((time + numSamples) >= noteDuration)
            {
                int offset = juce::jmax(0, juce::jmin((int)(noteDuration - time), numSamples - 1));

                if (lastNoteValue >= 0)
                    midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), offset);

                currentNote = (currentNote + 1) % arpPattern.size();
                lastNoteValue = arpPattern[currentNote];
                midi.addEvent(juce::MidiMessage::noteOn(1, lastNoteValue, (juce::uint8)127), offset);

                durationCounter++;
                time = (time + numSamples) - noteDuration;
            }
            else
            {
                time += numSamples;
            }

            return;
        }
    }

    // mode 3: both
    if (mode == 3)
    {
        if (notes.isEmpty())
        {
            if (lastNoteValue >= 0)
            {
                midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), 0);
                lastNoteValue = -1;
            }
            arpPattern.clear();
            chordNotes.clear();
            activeChordNotes.clear();
            currentNote = 0;
            time = 0;
            durationCounter = 0;
            return;
        }

        if (newNotes.size() > 0 || removedNotes.size() > 0)
        {
            if (lastNoteValue >= 0)
            {
                midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), 0);
            }
            currentNote = 0;
            time = 0;
            durationCounter = 0;
        }

        juce::Array<int> workingNotes;
        if (notes.size() == 1)
        {
            generateChord(notes[0]);
            for (int n : chordNotes)
                workingNotes.add(n);
        }
        else
        {
            for (int n : notes)
                workingNotes.add(n);
        }

        
        arpPattern.clear();
        for (int octave = 0; octave < numOctaves; ++octave)
        {
            if (direction == 1) // ascending
            {
                for (int n : workingNotes)
                {
                    int note = n + 12 * octave;
                    if (note <= 127)
                        arpPattern.add(note);
                }
            }
            else // descending
            {
                for (int i = workingNotes.size() - 1; i >= 0; --i)
                {
                    int note = workingNotes[i] + 12 * octave;
                    if (note <= 127)
                        arpPattern.add(note);
                }
            }
        }

        if (arpPattern.isEmpty()) return;

        int noteDuration = getNoteDuration(durationCounter);

        if ((time + numSamples) >= noteDuration)
        {
            int offset = juce::jmax(0, juce::jmin((int)(noteDuration - time), numSamples - 1));

            if (lastNoteValue >= 0)
                midi.addEvent(juce::MidiMessage::noteOff(1, lastNoteValue), offset);

            currentNote = (currentNote + 1) % arpPattern.size();
            lastNoteValue = arpPattern[currentNote];
            midi.addEvent(juce::MidiMessage::noteOn(1, lastNoteValue, (juce::uint8)127), offset);

            durationCounter++;
            time = (time + numSamples) - noteDuration;
        }
        else
        {
            time += numSamples;
        }

        return;
    }
}
         


//==============================================================================
bool A1StarterAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* A1StarterAudioProcessor::createEditor()
{
    return new A1StarterAudioProcessorEditor (*this);
}

//==============================================================================
void A1StarterAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void A1StarterAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new A1StarterAudioProcessor();
}
