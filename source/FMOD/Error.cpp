#include "FMOD/Error.h"

#include <system/string.h>

#include "FMOD/RESULT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(2778602572u, ::FMOD::Error, ThisTypeBaseTypesInfo);

System::String Error::String(RESULT errcode)
{
    switch (errcode)
    {
        case FMOD::RESULT::OK:
            return u"No errors.";
        
        case FMOD::RESULT::ERR_BADCOMMAND:
            return u"Tried to call a function on a data type that does not allow this type of functionality (ie calling Sound::lock on a streaming sound).";
        
        case FMOD::RESULT::ERR_CHANNEL_ALLOC:
            return u"Error trying to allocate a channel.";
        
        case FMOD::RESULT::ERR_CHANNEL_STOLEN:
            return u"The specified channel has been reused to play another sound.";
        
        case FMOD::RESULT::ERR_DMA:
            return u"DMA Failure.  See debug output for more information.";
        
        case FMOD::RESULT::ERR_DSP_CONNECTION:
            return u"DSP connection error.  Connection possibly caused a cyclic dependency or connected dsps with incompatible buffer counts.";
        
        case FMOD::RESULT::ERR_DSP_DONTPROCESS:
            return u"DSP return code from a DSP process query callback.  Tells mixer not to call the process callback and therefore not consume CPU.  Use this to optimize the DSP graph.";
        
        case FMOD::RESULT::ERR_DSP_FORMAT:
            return u"DSP Format error.  A DSP unit may have attempted to connect to this network with the wrong format, or a matrix may have been set with the wrong size if the target unit has a specified channel map.";
        
        case FMOD::RESULT::ERR_DSP_INUSE:
            return u"DSP is already in the mixer's DSP network. It must be removed before being reinserted or released.";
        
        case FMOD::RESULT::ERR_DSP_NOTFOUND:
            return u"DSP connection error.  Couldn't find the DSP unit specified.";
        
        case FMOD::RESULT::ERR_DSP_RESERVED:
            return u"DSP operation error.  Cannot perform operation on this DSP as it is reserved by the system.";
        
        case FMOD::RESULT::ERR_DSP_SILENCE:
            return u"DSP return code from a DSP process query callback.  Tells mixer silence would be produced from read, so go idle and not consume CPU.  Use this to optimize the DSP graph.";
        
        case FMOD::RESULT::ERR_DSP_TYPE:
            return u"DSP operation cannot be performed on a DSP of this type.";
        
        case FMOD::RESULT::ERR_FILE_BAD:
            return u"Error loading file.";
        
        case FMOD::RESULT::ERR_FILE_COULDNOTSEEK:
            return u"Couldn't perform seek operation.  This is a limitation of the medium (ie netstreams) or the file format.";
        
        case FMOD::RESULT::ERR_FILE_DISKEJECTED:
            return u"Media was ejected while reading.";
        
        case FMOD::RESULT::ERR_FILE_EOF:
            return u"End of file unexpectedly reached while trying to read essential data (truncated?).";
        
        case FMOD::RESULT::ERR_FILE_ENDOFDATA:
            return u"End of current chunk reached while trying to read data.";
        
        case FMOD::RESULT::ERR_FILE_NOTFOUND:
            return u"File not found.";
        
        case FMOD::RESULT::ERR_FORMAT:
            return u"Unsupported file or audio format.";
        
        case FMOD::RESULT::ERR_HEADER_MISMATCH:
            return u"There is a version mismatch between the FMOD header and either the FMOD Studio library or the FMOD Low Level library.";
        
        case FMOD::RESULT::ERR_HTTP:
            return u"A HTTP error occurred. This is a catch-all for HTTP errors not listed elsewhere.";
        
        case FMOD::RESULT::ERR_HTTP_ACCESS:
            return u"The specified resource requires authentication or is forbidden.";
        
        case FMOD::RESULT::ERR_HTTP_PROXY_AUTH:
            return u"Proxy authentication is required to access the specified resource.";
        
        case FMOD::RESULT::ERR_HTTP_SERVER_ERROR:
            return u"A HTTP server error occurred.";
        
        case FMOD::RESULT::ERR_HTTP_TIMEOUT:
            return u"The HTTP request timed out.";
        
        case FMOD::RESULT::ERR_INITIALIZATION:
            return u"FMOD was not initialized correctly to support this function.";
        
        case FMOD::RESULT::ERR_INITIALIZED:
            return u"Cannot call this command after System::init.";
        
        case FMOD::RESULT::ERR_INTERNAL:
            return u"An error occurred that wasn't supposed to.  Contact support.";
        
        case FMOD::RESULT::ERR_INVALID_FLOAT:
            return u"Value passed in was a NaN, Inf or denormalized float.";
        
        case FMOD::RESULT::ERR_INVALID_HANDLE:
            return u"An invalid object handle was used.";
        
        case FMOD::RESULT::ERR_INVALID_PARAM:
            return u"An invalid parameter was passed to this function.";
        
        case FMOD::RESULT::ERR_INVALID_POSITION:
            return u"An invalid seek position was passed to this function.";
        
        case FMOD::RESULT::ERR_INVALID_SPEAKER:
            return u"An invalid speaker was passed to this function based on the current speaker mode.";
        
        case FMOD::RESULT::ERR_INVALID_SYNCPOINT:
            return u"The syncpoint did not come from this sound handle.";
        
        case FMOD::RESULT::ERR_INVALID_THREAD:
            return u"Tried to call a function on a thread that is not supported.";
        
        case FMOD::RESULT::ERR_INVALID_VECTOR:
            return u"The vectors passed in are not unit length, or perpendicular.";
        
        case FMOD::RESULT::ERR_MAXAUDIBLE:
            return u"Reached maximum audible playback count for this sound's soundgroup.";
        
        case FMOD::RESULT::ERR_MEMORY:
            return u"Not enough memory or resources.";
        
        case FMOD::RESULT::ERR_MEMORY_CANTPOINT:
            return u"Can't use FMOD_OPENMEMORY_POINT on non PCM source data, or non mp3/xma/adpcm data if FMOD_CREATECOMPRESSEDSAMPLE was used.";
        
        case FMOD::RESULT::ERR_NEEDS3D:
            return u"Tried to call a command on a 2d sound when the command was meant for 3d sound.";
        
        case FMOD::RESULT::ERR_NEEDSHARDWARE:
            return u"Tried to use a feature that requires hardware support.";
        
        case FMOD::RESULT::ERR_NET_CONNECT:
            return u"Couldn't connect to the specified host.";
        
        case FMOD::RESULT::ERR_NET_SOCKET_ERROR:
            return u"A socket error occurred.  This is a catch-all for socket-related errors not listed elsewhere.";
        
        case FMOD::RESULT::ERR_NET_URL:
            return u"The specified URL couldn't be resolved.";
        
        case FMOD::RESULT::ERR_NET_WOULD_BLOCK:
            return u"Operation on a non-blocking socket could not complete immediately.";
        
        case FMOD::RESULT::ERR_NOTREADY:
            return u"Operation could not be performed because specified sound/DSP connection is not ready.";
        
        case FMOD::RESULT::ERR_OUTPUT_ALLOCATED:
            return u"Error initializing output device, but more specifically, the output device is already in use and cannot be reused.";
        
        case FMOD::RESULT::ERR_OUTPUT_CREATEBUFFER:
            return u"Error creating hardware sound buffer.";
        
        case FMOD::RESULT::ERR_OUTPUT_DRIVERCALL:
            return u"A call to a standard soundcard driver failed, which could possibly mean a bug in the driver or resources were missing or exhausted.";
        
        case FMOD::RESULT::ERR_OUTPUT_FORMAT:
            return u"Soundcard does not support the specified format.";
        
        case FMOD::RESULT::ERR_OUTPUT_INIT:
            return u"Error initializing output device.";
        
        case FMOD::RESULT::ERR_OUTPUT_NODRIVERS:
            return u"The output device has no drivers installed.  If pre-init, FMOD_OUTPUT_NOSOUND is selected as the output mode.  If post-init, the function just fails.";
        
        case FMOD::RESULT::ERR_PLUGIN:
            return u"An unspecified error has been returned from a plugin.";
        
        case FMOD::RESULT::ERR_PLUGIN_MISSING:
            return u"A requested output, dsp unit type or codec was not available.";
        
        case FMOD::RESULT::ERR_PLUGIN_RESOURCE:
            return u"A resource that the plugin requires cannot be found. (ie the DLS file for MIDI playback)";
        
        case FMOD::RESULT::ERR_PLUGIN_VERSION:
            return u"A plugin was built with an unsupported SDK version.";
        
        case FMOD::RESULT::ERR_RECORD:
            return u"An error occurred trying to initialize the recording device.";
        
        case FMOD::RESULT::ERR_REVERB_CHANNELGROUP:
            return u"Reverb properties cannot be set on this channel because a parent channelgroup owns the reverb connection.";
        
        case FMOD::RESULT::ERR_REVERB_INSTANCE:
            return u"Specified instance in FMOD_REVERB_PROPERTIES couldn't be set. Most likely because it is an invalid instance number or the reverb doesn't exist.";
        
        case FMOD::RESULT::ERR_SUBSOUNDS:
            return u"The error occurred because the sound referenced contains subsounds when it shouldn't have, or it doesn't contain subsounds when it should have.  The operation may also not be able to be performed on a parent sound.";
        
        case FMOD::RESULT::ERR_SUBSOUND_ALLOCATED:
            return u"This subsound is already being used by another sound, you cannot have more than one parent to a sound.  Null out the other parent's entry first.";
        
        case FMOD::RESULT::ERR_SUBSOUND_CANTMOVE:
            return u"Shared subsounds cannot be replaced or moved from their parent stream, such as when the parent stream is an FSB file.";
        
        case FMOD::RESULT::ERR_TAGNOTFOUND:
            return u"The specified tag could not be found or there are no tags.";
        
        case FMOD::RESULT::ERR_TOOMANYCHANNELS:
            return u"The sound created exceeds the allowable input channel count.  This can be increased using the 'maxinputchannels' parameter in System::setSoftwareFormat.";
        
        case FMOD::RESULT::ERR_TRUNCATED:
            return u"The retrieved string is too long to fit in the supplied buffer and has been truncated.";
        
        case FMOD::RESULT::ERR_UNIMPLEMENTED:
            return u"Something in FMOD hasn't been implemented when it should be! contact support!";
        
        case FMOD::RESULT::ERR_UNINITIALIZED:
            return u"This command failed because System::init or System::setDriver was not called.";
        
        case FMOD::RESULT::ERR_UNSUPPORTED:
            return u"A command issued was not supported by this object.  Possibly a plugin without certain callbacks specified.";
        
        case FMOD::RESULT::ERR_VERSION:
            return u"The version number of this file format is not supported.";
        
        case FMOD::RESULT::ERR_EVENT_ALREADY_LOADED:
            return u"The specified bank has already been loaded.";
        
        case FMOD::RESULT::ERR_EVENT_LIVEUPDATE_BUSY:
            return u"The live update connection failed due to the game already being connected.";
        
        case FMOD::RESULT::ERR_EVENT_LIVEUPDATE_MISMATCH:
            return u"The live update connection failed due to the game data being out of sync with the tool.";
        
        case FMOD::RESULT::ERR_EVENT_LIVEUPDATE_TIMEOUT:
            return u"The live update connection timed out.";
        
        case FMOD::RESULT::ERR_EVENT_NOTFOUND:
            return u"The requested event, bus or vca could not be found.";
        
        case FMOD::RESULT::ERR_STUDIO_UNINITIALIZED:
            return u"The Studio::System object is not yet initialized.";
        
        case FMOD::RESULT::ERR_STUDIO_NOT_LOADED:
            return u"The specified resource is not loaded, so it can't be unloaded.";
        
        case FMOD::RESULT::ERR_INVALID_STRING:
            return u"An invalid string was passed to this function.";
        
        case FMOD::RESULT::ERR_ALREADY_LOCKED:
            return u"The specified resource is already locked.";
        
        case FMOD::RESULT::ERR_NOT_LOCKED:
            return u"The specified resource is not locked, so it can't be unlocked.";
        
        case FMOD::RESULT::ERR_RECORD_DISCONNECTED:
            return u"The specified recording driver has been disconnected.";
        
        case FMOD::RESULT::ERR_TOOMANYSAMPLES:
            return u"The length provided exceed the allowable limit.";
        
        default: 
            return u"Unknown error.";
        
    }
}

} // namespace FMOD
