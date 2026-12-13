//
//  DLABDevice.h
//  DLABridging
//
//  Created by Takashi Mochizuki on 2017/08/26.
//  Copyright © 2017-2026 MyCometG3. All rights reserved.
//

/* This software is released under the MIT License, see LICENSE.txt. */

#import <Cocoa/Cocoa.h>
#import <CoreMedia/CoreMedia.h>
#import <CoreVideo/CoreVideo.h>
#import <DLABridging/DLABConstants.h>

@class DLABDevice;
@class DLABVideoSetting;
@class DLABAudioSetting;
@class DLABTimecodeSetting;
@class DLABProfileAttributes;
@class DLABFrameMetadata;
@class DLABDeckControl;

/* =================================================================================== */
/*
 : Following interfaces are not supported. (Section # are from SDK 16.0 pdf)
 : 2.5.8 IDeckLinkVideoFrame3DExtensions
 : 2.5.25 IDeckLinkGLScreenPreviewHelper
 : 2.5.26 IDeckLinkCocoaScreenPreviewCallback
 : 2.5.27 IDeckLinkDX9ScreenPreviewHelper
 : 2.5.34 IDeckLinkEncoderInput
 : 2.5.35 IDeckLinkEncoderInputCallback
 : 2.5.36 IDeckLinkEncoderPacket
 : 2.5.37 IDeckLinkEncoderVideoPacket
 : 2.5.38 IDeckLinkEncoderAudioPacket
 : 2.5.39 IDeckLinkH265NALPacket
 : 2.5.40 IDeckLinkEncoderConfiguration
 : 2.5.43 IDeckLinkVideoConversion
 : 2.5.49 IDeskLinkMetalScreenPreviewHelper
 : 2.5.50 IDeckLinkWPFDX9ScreenPreviewHelper
 : 2.5.51 IDeckLinkMacOutput
 : 2.5.52 IDeckLinkMacVideoBuffer
 : 2.5.53 IDeckLinkVideoBuffer
 : 2.5.54 IDeckLinkVideoBufferAllocatorProvider
 : 2.5.55 IDeckLinkVideoBufferAllocator
 : 2.5.57 IDeckLinkIPExtensions
 : 2.5.58 IDeckLinkIPFlowIterator
 : 2.5.59 IDeckLinkIPFlow
 : 2.5.60 IDeckLinkIPFlowAttributes
 : 2.5.61 IDeckLinkIPFlowStatus
 : 2.5.62 IDeckLinkIPFlowSetting
 : 2.6.x Any Streaming Interface APIs */
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 DLABOutputPlaybackDelegate provides caller to handle output queueing.
 */
@protocol DLABOutputPlaybackDelegate <NSObject>
@required

/**
 Called when new output VideoFrame is ready to be queued.
 
 @param sender Source DLABDevice object.
 */
- (void)renderVideoFrameOfDevice:(DLABDevice*)sender;

/**
 Called when new output AudioSamples are ready to be queued.
 
 @param sender Source DLABDevice object.
 */
- (void)renderAudioSamplesOfDevice:(DLABDevice*)sender;
@optional

/**
 Called when sceduled playback is stopped.
 
 @param sender Source DLABDevice object.
 */
- (void)scheduledPlaybackHasStoppedOfDevice:(DLABDevice*)sender;
@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 DLABInputCaptureDelegate provides caller to handle input frames and format change event.
 */
@protocol DLABInputCaptureDelegate <NSObject>
@required

/**
 Called when new input VideoSample is available.
 
 @param sampleBuffer CMSampleBufferRef for Video
 @param sender Source DLABDevice object.
 */
- (void)processCapturedVideoSample:(CMSampleBufferRef)sampleBuffer
                          ofDevice:(DLABDevice*)sender;

/**
 Called when new input AudioSample is available.
 
 @param sampleBuffer CMSampleBufferRef for Audio
 @param sender Source DLABDevice object.
 */
- (void)processCapturedAudioSample:(CMSampleBufferRef)sampleBuffer
                          ofDevice:(DLABDevice*)sender;
@optional

/**
 Called when new input VideoSample with Timecode is available.
 
 @param sampleBuffer CMSampleBufferRef for Video
 @param setting DLABTimecodeSetting for this VideoSample
 @param sender Source DLABDevice object.
 */
- (void)processCapturedVideoSample:(CMSampleBufferRef)sampleBuffer
                   timecodeSetting:(DLABTimecodeSetting*)setting
                          ofDevice:(DLABDevice*)sender;

/**
 Called when input video format change is detected.
 
 Caller can do either 1) stop stream, or 2) apply new setting.
 
 1) To stop stream do following:
 
 : stopStreamsWithError:
 
 2) To apply new setting do following in sequence:
 
 : pauseStreamsWithError:
 : enableVideoInputWithVideoSetting:error:
 : flushStreamsWithError:
 : startStreamsWithError:
 
 (Please refer to BlackMagic Decklink SDK.pdf 2.4.6 Automatic Mode Detection)
 
 @param newVideoSetting New VideoSetting
 @param events DLABVideoInputFormatChangedEvent
 @param flags DLABDetectedVideoInputFormatFlag
 @param sender Source DLABDevice object.
 */
- (void)processInputFormatChangeWithVideoSetting:(nullable DLABVideoSetting*)newVideoSetting
                                          events:(DLABVideoInputFormatChangedEvent)events
                                           flags:(DLABDetectedVideoInputFormatFlag)flags
                                        ofDevice:(DLABDevice*)sender;

/*
 */
@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 DLABStatusChangeDelegate protocol provides caller to know when status update is detected.
 */
@protocol DLABStatusChangeDelegate <NSObject>
@required
/**
 Called when status udpate is detected.
 
 @param statusID DLABDeckLinkStatus
 */
- (void)statusChanged:(DLABDeckLinkStatus)statusID
             ofDevice:(DLABDevice*)sender;
@optional
@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 DLABPrefsChangeDelegate protocol provides caller to know when preference update is detected.
 */
@protocol DLABPrefsChangeDelegate <NSObject>
@required
/**
 Called when preference update is detected.
 */
- (void)prefsChangedOfDevice:(DLABDevice*)sender;
@optional
@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 DLABProfileChangeDelegate protocol provides caller to know when profile update is detected.
 */
@protocol DLABProfileChangeDelegate <NSObject>
@required
/**
 Called when profile is about to update.
 
 @param attributesObj DLABProfileAttributes
 @param device DLABDevice
 @param streamsWillBeForcedToStop streamsWillBeForcedToStop
 */
- (void) willApplyProfileAttributes:(DLABProfileAttributes*) attributesObj
                           toDevice:(DLABDevice*) device
                           stopping:(BOOL)streamsWillBeForcedToStop;
/**
 Called when profile is updated.
 
 @param attributesObj DLABProfileAttributes
 @param device DLABDevice
 */
- (void) didApplyProfileAttributes:(DLABProfileAttributes*) attributesObj
                          toDevice:(DLABDevice*) device;
@optional
@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 Experimental VANC support: VANC callback block // deprecated
 
 This block is called in sync on delegate queue. You should process immediately.
 
 - output: This block is called prior to outputVideoFrame is scheduled
 
 - input : This block is called prior to inputVideoSample delegate call is performed
 
 If you define multiple line numbers of interest, callbacks are performed in sequence.
 
 Buffer length is available from videoSetting.rowBytes.
 @param timingInfo TimingInfo of current Video Frame
 @param lineNumber lineNumber of VANC buffer.
 @param buffer VANC buffer of specified lineNumber.
 @return Return FALSE if further call is not required.
 */
typedef BOOL (^VANCHandler) (CMSampleTimingInfo timingInfo, uint32_t lineNumber, void* _Nonnull buffer) DEPRECATED_MSG_ATTRIBUTE("Deprecated since SDK 16.0.");

/**
 VANC Packet support : VANC Capture callback block
 
 This block is called in sync on delegate queue. You should process immediately.
 Sequence of callback will be triggered until you returned FALSE (when you finish all of VANC packets).
 
 - input : This block is called prior to inputVideoSample  delegate call is performed
 
 @param timingInfo TimingInfo of Video Input Frame
 @param did Data ID (DID) for ancillary packet.
 @param sdid Secondary Data ID (SDID) for ancillary packet.
 @param lineNumber lineNumber of VANC buffer.
 @param dataStreamIndex the data stream index for ancillary packet.
 @param data VANC Packet data encoded in bmdAncillaryPacketFormatUInt8 format.
 @return Return FALSE if further call is not required.
 */
typedef BOOL (^InputVANCPacketHandler) (CMSampleTimingInfo timingInfo,
                                        uint8_t did,
                                        uint8_t sdid,
                                        uint32_t lineNumber,
                                        uint8_t dataStreamIndex,
                                        NSData* data);

/**
 Ancillary packet support : capture callback block (SDK 15.3 or later)
 
 This block is called in sync on delegate queue. You should process immediately.
 Sequence of callback will be triggered until you returned FALSE (when you finish all ancillary packets).
 
 - input : This block is called prior to inputVideoSample delegate call is performed
 
 @param timingInfo TimingInfo of Video Input Frame
 @param did Data ID (DID) for ancillary packet.
 @param sdid Secondary Data ID (SDID) for ancillary packet.
 @param lineNumber lineNumber of ancillary buffer.
 @param dataStreamIndex the data stream index for ancillary packet.
 @param dataSpace the location of ancillary packet.
 @param data Ancillary packet data encoded in bmdAncillaryPacketFormatUInt8 format.
 @return Return FALSE if further call is not required.
 */
typedef BOOL (^InputAncillaryPacketHandler) (CMSampleTimingInfo timingInfo,
                                             uint8_t did,
                                             uint8_t sdid,
                                             uint32_t lineNumber,
                                             uint8_t dataStreamIndex,
                                             DLABAncillaryDataSpace dataSpace,
                                             NSData* data);

/**
 VANC Packet support : VANC Playback callback block
 
 This block is called in sync on delegate queue. You should process immediately.
 Sequence of callback will be triggered until you returned nil (when you finish all of VANC packets).
 
 - output : This block is called prior to outputVideoFrame is scheduled
 
 @param timingInfo TimingInfo of Output Video Frame
 @param did Data ID (DID) for ancillary packet.
 @param sdid Secondary Data ID (SDID) for ancillary packet.
 @param lineNumber lineNumber of VANC buffer.
 @param dataStreamIndex the data stream index for ancillary packet.
 @return data VANC Packet data encoded in bmdAncillaryPacketFormatUInt8 format. Return nil if further calls are not required.
 */
typedef NSData* _Nullable (^OutputVANCPacketHandler) (CMSampleTimingInfo timingInfo,
                                                      uint8_t* _Nonnull did,
                                                      uint8_t* _Nonnull sdid,
                                                      uint32_t* _Nonnull lineNumber,
                                                      uint8_t* _Nonnull dataStreamIndex);

/**
 Ancillary packet support : playback callback block (SDK 15.3 or later)
 
 This block is called in sync on delegate queue. You should process immediately.
 Sequence of callback will be triggered until you returned nil (when you finish all ancillary packets).
 
 - output : This block is called prior to outputVideoFrame is scheduled
 
 @param timingInfo TimingInfo of Output Video Frame
 @param did Data ID (DID) for ancillary packet.
 @param sdid Secondary Data ID (SDID) for ancillary packet.
 @param lineNumber lineNumber of ancillary buffer.
 @param dataStreamIndex the data stream index for ancillary packet.
 @param dataSpace the location of ancillary packet.
 @return data Ancillary packet data encoded in bmdAncillaryPacketFormatUInt8 format. Return nil if further calls are not required.
 */
typedef NSData* _Nullable (^OutputAncillaryPacketHandler) (CMSampleTimingInfo timingInfo,
                                                           uint8_t* _Nonnull did,
                                                           uint8_t* _Nonnull sdid,
                                                           uint32_t* _Nonnull lineNumber,
                                                           uint8_t* _Nonnull dataStreamIndex,
                                                           DLABAncillaryDataSpace* _Nonnull dataSpace);
NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 Experimental frame metadata support: frame metadata callback block
 
 This block is called in sync on delegate queue. You should update frame metadata for output frame immediately.
 
 - output: This block is called prior to outputVideoFrame is scheduled
 - Output RTP timestamp (bmdDeckLinkFrameMetadataOutputRTPTimestamp, 'rtpo') is valid only during/after ScheduledFrameCompleted and is not available in this pre-schedule callback. Use outputFrameCompletionHandler to receive outputRTPTimestamp after completion.
 
 @param timingInfo TimingInfo of Output Video Frame
 @param frameMetadata The FrameMetadata for output frame to be embeded.
 @return Return FALSE if frameMetadata is not required for this frame.
 */
typedef BOOL (^OutputFrameMetadataHandler) (CMSampleTimingInfo timingInfo,
                                            DLABFrameMetadata* frameMetadata);

/**
 Experimental frame metadata support: frame metadata callback block
 
 This block is called in sync on delegate queue. You should process frame metadata for input frame immediately.
 
 - input : This block is called prior to inputVideoSample delegate call is performed
 - Called when IDeckLinkVideoFrameMetadataExtensions is available. This may include non-HDR frames (e.g. to read inputRTPTimestamp).
 - HDR metadata fields may be unavailable (-1/nil) when the frame does not contain HDR metadata; check each field as needed.
 
 @param timingInfo TimingInfo of Input Video Frame
 @param frameMetadata The FrameMetadata from input frame (HDR metadata and/or inputRTPTimestamp).
 */
typedef void (^InputFrameMetadataHandler) (CMSampleTimingInfo timingInfo,
                                           DLABFrameMetadata* frameMetadata);

/**
 Output frame completion callback block.

 Called asynchronously on delegate queue after the completed frame has been returned to the internal frame pool.
 - result: DeckLink output frame completion result (`DLABOutputFrameCompletionResult`; raw cast, unknown future values are passed through).
 - outputRTPTimestamp: Output RTP timestamp. -1 if unavailable.
   - SDK 16.6+: bmdDeckLinkFrameMetadataOutputRTPTimestamp ('rtpo')
   - SDK 16.0-16.5: legacy bmdDeckLinkFrameMetadataRTPTimestamp ('rtpt') on completion path (valid when the frame was not rescheduled; per DeckLinkAPI_v16_5.h)
   - SDK <16.0: unavailable
 Handler runs on delegate queue (not the DeckLink callback thread). Keep work short to avoid delaying subsequent delegate callbacks.
 */
typedef void (^OutputFrameCompletionHandler)(DLABOutputFrameCompletionResult result,
                                             int64_t outputRTPTimestamp);

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

/**
 General DeckLink Device object, wrapper of multiple original DeckLink API C++ objects.
 
 ### Property Access
 - Public property access is generally serialized by the caller. The following lazy getters provide internal synchronization via @synchronized(self): outputVideoSettingArray, inputVideoSettingArray, deckControl.
 - Delegate callbacks and block handlers are executed on the dedicated serial delegate queue; they do not require additional synchronization for internal state transitions.
 
 ### Internal Concurrency
 - Internal DeckLink I/O callbacks are dispatched to three dedicated serial queues: captureQueue, playbackQueue, and delegateQueue.
 */
@interface DLABDevice : NSObject

- (instancetype) init NS_UNAVAILABLE;

/**
 Revalidate device attributes. Use this while profileActivated callback.
 */
- (void) validate;

/**
 Shutdown device. Use this while profileChanging callback. Stream should be stopped first.
 */
- (void) shutdown;

/* =================================================================================== */
// MARK: (Public) - Readonly
/* =================================================================================== */

// Ready on init

/**
 Device's DLABAttributeModelName value.
 */
@property (nonatomic, copy, readonly) NSString *modelName;

/**
 Device's DLABAttributeDisplayName value.
 */
@property (nonatomic, copy, readonly) NSString *displayName;

/**
 Device's DLABAttributePersistentID value.
 */
@property (nonatomic, assign, readonly) int64_t persistentID;

/**
 Device's DLABAttributeDeviceGroupID value.
 */
@property (nonatomic, assign, readonly) int64_t deviceGroupID;

/**
 Device's DLABAttributeTopologicalID value.
 */
@property (nonatomic, assign, readonly) int64_t topologicalID;

/**
 Device's DLABAttributeNumberOfSubDevices value.
 */
@property (nonatomic, assign, readonly) int64_t numberOfSubDevices;

/**
 Device's DLABAttributeSubDeviceIndex value.
 */
@property (nonatomic, assign, readonly) int64_t subDeviceIndex;

/**
 Device's DLABAttributeProfileID value.
 */
@property (nonatomic, assign, readonly) int64_t profileID;

/**
 Device's DLABAttributeDuplex value.
 */
@property (nonatomic, assign, readonly) int64_t duplex;

/**
 Detail bitmask of DLABVideoIOSupport. You can examine what kind of keying feature is supported.
 */
@property (nonatomic, assign, readonly) DLABVideoIOSupport supportFlag; // uint32_t

/**
 Convenience flag if the device supports capture (input stream).
 */
@property (nonatomic, assign, readonly) BOOL supportCapture;

/**
 Convenience flag if the device supports playback (output stream).
 */
@property (nonatomic, assign, readonly) BOOL supportPlayback;

/**
 Convenience flag if the device supports keying (output stream).
 */
@property (nonatomic, assign, readonly) BOOL supportKeying;

/**
 Convenience flag if the device supports format change detection (input stream).
 */
@property (nonatomic, assign, readonly) BOOL supportInputFormatDetection;

/**
 Device's DLABAttributeSupportsHDRMetadata value.
 */
@property (nonatomic, assign, readonly) BOOL supportHDRMetadata;

/**
 Device's DLABAttributeSupportsRec2020Keying value.
 */
@property (nonatomic, assign, readonly) BOOL supportRec2020Keying;

// Ready while video enabled

/**
 Currently available output VideoSetting. Ready while enabled.
 */
@property (nonatomic, strong, readonly, nullable) DLABVideoSetting* outputVideoSetting;

/**
 Currently available input VideoSetting. Ready while enabled.
 */
@property (nonatomic, strong, readonly, nullable) DLABVideoSetting* inputVideoSetting;

// Ready while audio enabled

/**
 Currently available output AudioSetting. Ready while enabled.
 */
@property (nonatomic, strong, readonly, nullable) DLABAudioSetting* outputAudioSetting;

/**
 Currently available input AudioSetting. Ready while enabled.
 */
@property (nonatomic, strong, readonly, nullable) DLABAudioSetting* inputAudioSetting;

/* =================================================================================== */
// MARK: (Public) - Readwrite
/* =================================================================================== */

/**
 Set bool value in NSNumber<BOOL>* form to update DLABConfiguration.SwapHDMICh3AndCh4OnInput.
 NOTE: Calling enableAudio* would fail if the device does not support bmdDeckLinkConfigSwapHDMICh3AndCh4OnInput flag.
 */
@property (nonatomic, copy, readwrite, nullable) NSNumber* swapHDMICh3AndCh4OnInput;

/**
 Set bool value in NSNumber<BOOL>* form to update DLABConfiguration.SwapHDMICh3AndCh4OnOutput.
 NOTE: Calling enableAudio* would fail if the device does not support bmdDeckLinkConfigSwapHDMICh3AndCh4OnOutput flag.
 */
@property (nonatomic, copy, readwrite, nullable) NSNumber* swapHDMICh3AndCh4OnOutput;

/* =================================================================================== */
// MARK: (Public) - Video Setting Array
/* =================================================================================== */

// lazy instantiation

/**
 Device supported output VideoSetting templates. For reference only.
 */
@property (nonatomic, copy, readonly, nullable) NSArray<DLABVideoSetting*> *outputVideoSettingArray;

/**
 Device supported input VideoSetting templates. For reference only.
 */
@property (nonatomic, copy, readonly, nullable) NSArray<DLABVideoSetting*> *inputVideoSettingArray;

/* =================================================================================== */
// MARK: (Public) - DeckControl support (experimental)
/* =================================================================================== */

/**
 Experimental DeckControl support. Returns nil if DeckControl is not available.
 */
@property (nonatomic, strong, readonly, nullable) DLABDeckControl* deckControl;

/* =================================================================================== */
// MARK: (Public) - Delegate
/* =================================================================================== */

/**
 Caller should populate to receive DLABOutputPlaybackDelegate call.
 */
@property (nonatomic, weak, nullable) id<DLABOutputPlaybackDelegate> outputDelegate;

/**
 Caller should populate to receive DLABInputCaptureDelegate call.
 */
@property (nonatomic, weak, nullable) id<DLABInputCaptureDelegate> inputDelegate;

/**
 Caller should populate to receive DLABStatusChangeDelegate call.
 */
@property (nonatomic, weak, nullable) id<DLABStatusChangeDelegate> statusDelegate;

/**
 Caller should populate to receive DLABPrefsChangeDelegate call.
 */
@property (nonatomic, weak, nullable) id<DLABPrefsChangeDelegate> prefsDelegate;

/**
 Caller should populate to receive DLABProfileChangeDelegate call.
 */
@property (nonatomic, weak, nullable) id<DLABProfileChangeDelegate> profileDelegate;

/* =================================================================================== */
// MARK: (Public) - VANC support
/* =================================================================================== */

/**
 Experimental VANC support: Caller should populate interested line numbers of VANC data. // deprecated
 */
@property (nonatomic, strong, nullable) NSArray<NSNumber*> *inputVANCLines DEPRECATED_MSG_ATTRIBUTE("Deprecated since SDK 16.0.");

/**
 Experimental VANC support: Caller should populate VANC callback block. // deprecated
 */
@property (nonatomic, copy, nullable) VANCHandler inputVANCHandler DEPRECATED_MSG_ATTRIBUTE("Deprecated since SDK 16.0.");

/**
 Experimental VANC support: Caller should populate interested line numbers of VANC data. // deprecated
 */
@property (nonatomic, strong, nullable) NSArray<NSNumber*> *outputVANCLines DEPRECATED_MSG_ATTRIBUTE("Deprecated since SDK 16.0.");

/**
 Experimental VANC support: Caller should populate VANC callback block. // deprecated
 */
@property (nonatomic, copy, nullable) VANCHandler outputVANCHandler DEPRECATED_MSG_ATTRIBUTE("Deprecated since SDK 16.0.");

/**
 VANC Packet Capture support: Caller should populate VANC Packet callback block.
 */
@property (nonatomic, copy, nullable) InputVANCPacketHandler inputVANCPacketHandler;

/**
 VANC Packet Output support: Caller should populate VANC Packet callback block.
 */
@property (nonatomic, copy, nullable) OutputVANCPacketHandler outputVANCPacketHandler;

/**
 Ancillary packet capture support : Caller should populate ancillary packet callback block. (SDK 15.3 or later)
 */
@property (nonatomic, copy, nullable) InputAncillaryPacketHandler inputAncillaryPacketHandler;

/**
 Ancillary packet output support : Caller should populate ancillary packet callback block. (SDK 15.3 or later)
 */
@property (nonatomic, copy, nullable) OutputAncillaryPacketHandler outputAncillaryPacketHandler;

/* =================================================================================== */
// MARK: (Public) - Frame Metadata support (experimental)
/* =================================================================================== */

/**
 Experimental input frame metadata support: Caller should populate FrameMetadataHandler block for input.
 The handler is called when metadata extensions are available (including non-HDR frames) to expose fields such as inputRTPTimestamp.
 HDR metadata fields may be unavailable (-1/nil) on non-HDR frames.
 */
@property (nonatomic, copy, nullable) InputFrameMetadataHandler inputFrameMetadataHandler;

/**
 Experimental output frame metadata support: Caller should populate FrameMetadataHandler block for output.
 This is called before scheduling; output RTP timestamp ('rtpo', valid during/after ScheduledFrameCompleted) is not available here. Use outputFrameCompletionHandler to receive outputRTPTimestamp after completion.
 */
@property (nonatomic, copy, nullable) OutputFrameMetadataHandler outputFrameMetadataHandler;

/**
 Experimental output frame completion support: called when ScheduledFrameCompleted is received.
 The handler runs asynchronously on delegate queue after the completed frame has been returned to the internal frame pool.
 This is different from outputFrameMetadataHandler (pre-schedule).
 */
@property (nonatomic, copy, nullable) OutputFrameCompletionHandler outputFrameCompletionHandler;

/* =================================================================================== */
// MARK: (Public) - Debug vImageCopyBuffer support (experimental)
/* =================================================================================== */

/**
 Experimental - use vImageCopyBuffer() instead of simple memcpy().
 */
@property (nonatomic, assign) BOOL debugUsevImageCopyBuffer;

/**
 Experimental - use IDeckLinkVideoFrame - PixelFormat value to calculate pixelSize in bytes.
 */
@property (nonatomic, assign) BOOL debugCalcPixelSizeFast;

/* =================================================================================== */
// MARK: (Public) - Custom CVPixelBufferAttributes support
/* =================================================================================== */

/**
 Specify custom input CVPixelBufferAttibutes for input. Set nil to apply default attributes as:
 @{
 kCVPixelBufferBytesPerRowAlignmentKey:@(16),
 kCVPixelBufferIOSurfacePropertiesKey:@{},
 }
 */
@property (nonatomic, strong, readwrite, nullable) NSDictionary *inputPixelBufferAttributes;

/* =================================================================================== */
// MARK: (Public) - Key/Value
/* =================================================================================== */

// getter attributeID

/**
 Getter for DLABAttribute
 
 @param attributeID DLABAttribute
 @param error Error description if failed.
 @return Query result in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*) boolValueForAttribute:(DLABAttribute) attributeID
                                       error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABAttribute
 
 @param attributeID DLABAttribute
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForAttribute:(DLABAttribute) attributeID
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABAttribute
 
 @param attributeID DLABAttribute
 @param error Error description if failed.
 @return Query result in NSNumber<double>* form.
 */
- (nullable NSNumber*) doubleValueForAttribute:(DLABAttribute) attributeID
                                         error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABAttribute
 
 @param attributeID DLABAttribute
 @param error Error description if failed.
 @return Query result in NSString* form.
 */
- (nullable NSString*) stringValueForAttribute:(DLABAttribute) attributeID
                                         error:(NSError * _Nullable * _Nullable)error;

// getter configurationID

/**
 Getter for DLABConfiguration
 
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return Query result in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*) boolValueForConfiguration:(DLABConfiguration)configurationID
                                           error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration
 
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForConfiguration:(DLABConfiguration)configurationID
                                          error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration
 
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return Query result in NSNumber<double>* form.
 */
- (nullable NSNumber*) doubleValueForConfiguration:(DLABConfiguration)configurationID
                                             error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration
 
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return Query result in NSString* form.
 */
- (nullable NSString*) stringValueForConfiguration:(DLABConfiguration)configurationID
                                             error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration (Parameterized query)
 
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*) boolValueForConfiguration:(DLABConfiguration)configurationID
                                       withParam:(NSUInteger)param
                                           error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration (Parameterized query)
 
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForConfiguration:(DLABConfiguration)configurationID
                                      withParam:(NSUInteger)param
                                          error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration (Parameterized query)
 
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<double>* form.
 */
- (nullable NSNumber*) doubleValueForConfiguration:(DLABConfiguration)configurationID
                                         withParam:(NSUInteger)param
                                             error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABConfiguration (Parameterized query)
 
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSString* form.
 */
- (nullable NSString*) stringValueForConfiguration:(DLABConfiguration)configurationID
                                         withParam:(NSUInteger)param
                                             error:(NSError * _Nullable * _Nullable)error;

// setter configrationID

/**
 Setter for DLABConfiguration
 
 @param value BOOL value
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setBoolValue:(BOOL)value
     forConfiguration:(DLABConfiguration) configurationID
                error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration
 
 @param value NSInteger value
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setIntValue:(NSInteger)value
    forConfiguration:(DLABConfiguration) configurationID
               error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration
 
 @param value double_t value
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setDoubleValue:(double_t)value
       forConfiguration:(DLABConfiguration) configurationID
                  error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration
 
 @param value NSString* value
 @param configurationID DLABConfiguration
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setStringValue:(NSString*)value
       forConfiguration:(DLABConfiguration) configurationID
                  error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration (Parameterized update)
 
 @param value BOOL value
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setBoolValue:(BOOL)value
     forConfiguration:(DLABConfiguration) configurationID
            withParam:(NSUInteger)param
                error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration (Parameterized update)
 
 @param value NSInteger value
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setIntValue:(NSInteger)value
    forConfiguration:(DLABConfiguration) configurationID
           withParam:(NSUInteger)param
               error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration (Parameterized update)
 
 @param value double_t value
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setDoubleValue:(double_t)value
       forConfiguration:(DLABConfiguration) configurationID
              withParam:(NSUInteger)param
                  error:(NSError * _Nullable * _Nullable)error;

/**
 Setter for DLABConfiguration (Parameterized update)
 
 @param value NSString* value
 @param configurationID DLABConfiguration
 @param param Parameter for query.
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setStringValue:(NSString*)value
       forConfiguration:(DLABConfiguration) configurationID
              withParam:(NSUInteger)param
                  error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkConfiguration::WriteConfigurationToPreferences
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) writeConfigurationToPreferencesWithError:(NSError * _Nullable * _Nullable)error;

// getter statusID

/**
 Getter for DLABDeckLinkStatus
 
 @param statusID DLABDeckLinkStatus.
 @param error Error description if failed.
 @return Query result in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*) boolValueForStatus:(DLABDeckLinkStatus)statusID
                                    error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus
 
 @param statusID DLABDeckLinkStatus.
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForStatus:(DLABDeckLinkStatus)statusID
                                   error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus
 
 @param statusID DLABDeckLinkStatus.
 @param error Error description if failed.
 @return Query result in NSNumber<double>* form.
 */
- (nullable NSNumber*) doubleValueForStatus:(DLABDeckLinkStatus)statusID
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus
 
 @param statusID DLABDeckLinkStatus.
 @param error Error description if failed.
 @return Query result in NSString* form.
 */
- (nullable NSString*) stringValueForStatus:(DLABDeckLinkStatus)statusID
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus.
 
 @param statusID DLABDeckLinkStatus.
 @param requestSize Byte length of result. Specify 0 if unknown.
 @param error Error description if failed.
 @return Query result in NSMutableData* form.
 */
- (nullable NSMutableData*) dataValueForStatus:(DLABDeckLinkStatus)statusID
                                        ofSize:(NSUInteger) requestSize
                                         error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus (Parameterized query).
 
 @param statusID DLABDeckLinkStatus.
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*) boolValueForStatus:(DLABDeckLinkStatus)statusID
                                withParam:(NSUInteger)param
                                    error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus (Parameterized query).
 
 @param statusID DLABDeckLinkStatus.
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForStatus:(DLABDeckLinkStatus)statusID
                               withParam:(NSUInteger)param
                                   error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus (Parameterized query).
 
 @param statusID DLABDeckLinkStatus.
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<double>* form.
 */
- (nullable NSNumber*) doubleValueForStatus:(DLABDeckLinkStatus)statusID
                                  withParam:(NSUInteger)param
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus (Parameterized query).
 
 @param statusID DLABDeckLinkStatus.
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSString* form.
 */
- (nullable NSString*) stringValueForStatus:(DLABDeckLinkStatus)statusID
                                  withParam:(NSUInteger)param
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatus (Parameterized query).
 
 @param statusID DLABDeckLinkStatus.
 @param param Parameter for query.
 @param requestSize Byte length of result. Specify 0 if unknown.
 @param error Error description if failed.
 @return Query result in NSMutableData* form.
 */
- (nullable NSMutableData*) dataValueForStatus:(DLABDeckLinkStatus)statusID
                                     withParam:(NSUInteger)param
                                        ofSize:(NSUInteger) requestSize
                                         error:(NSError * _Nullable * _Nullable)error;

// getter statisticsID

/**
 Getter for DLABDeckLinkStatistics
 
 @param statisticID DLABDeckLinkStatistic.
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForStatistic:(DLABDeckLinkStatistic)statisticID
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatistics (Parameterized query).
 
 @param statisticID DLABDeckLinkStatistic.
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForStatistic:(DLABDeckLinkStatistic)statisticID
                                  withParam:(NSUInteger)param
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Getter for DLABDeckLinkStatistics (Parameterized query).
 
 @param statisticID DLABDeckLinkStatistic.
 @param param Parameter for query.
 @param error Error description if failed.
 @return Query result in NSString* form.
 */
- (nullable NSString*) stringValueForStatistic:(DLABDeckLinkStatistic)statisticID
                                     withParam:(NSUInteger)param
                                         error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: - output (public)
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

@interface DLABDevice (Output)

/* =================================================================================== */
// MARK: Setting
/* =================================================================================== */

/**
 Convenience constructer for Output Video Setting
 
 @param mode Video stream categoly (i.e. DLABDisplayModeNTSC, DLABDisplayModeHD1080i5994)
 @param format Raw pixel format type (i.e. DLABPixelFormat8BitYUV, DLABPixelFormat8BitBGRA)
 @param videoOutputFlag Additional flag of video (i.e. DLABVideoOutputFlagVANC)
 @param error Error description if failed.
 @return Output Video Setting Object.
 */
- (nullable DLABVideoSetting*)createOutputVideoSettingOfDisplayMode:(DLABDisplayMode)mode
                                                        pixelFormat:(DLABPixelFormat)format
                                                         outputFlag:(DLABVideoOutputFlag)videoOutputFlag
                                                              error:(NSError * _Nullable * _Nullable)error;

/**
 Convenience constructer for Output Video Setting
 
 @param displayMode Video stream categoly (i.e. DLABDisplayModeNTSC, DLABDisplayModeHD1080i5994)
 @param pixelFormat Raw pixel format type (i.e. DLABPixelFormat8BitYUV, DLABPixelFormat8BitBGRA)
 @param videoOutputFlag Additional flag of video (i.e. DLABVideoOutputFlagVANC)
 @param videoConnection Video connection types
 @param supportedVideoModeFlag Flags to describe supported video mode
 @param error Error description if failed.
 @return Output Video Setting Object.
 */
- (nullable DLABVideoSetting*)createOutputVideoSettingOfDisplayMode:(DLABDisplayMode)displayMode
                                                        pixelFormat:(DLABPixelFormat)pixelFormat
                                                         outputFlag:(DLABVideoOutputFlag)videoOutputFlag
                                                         connection:(DLABVideoConnection)videoConnection
                                                  supportedModeFlag:(DLABSupportedVideoModeFlag)supportedVideoModeFlag
                                                              error:(NSError * _Nullable * _Nullable)error;

/**
 Convenience constructer for Output Audio Setting
 
 @param type BitsPerSample. Either 16 or 32 are supported.
 @param count Number of audio channel. 1 for Mono, 2 for Stereo. 16 max for discrete.
 @param rate Sample frame rate. Only 48000 Hz is supported.
 @param error Error description if failed.
 @return Output Audio Setting object.
 */
- (nullable DLABAudioSetting*)createOutputAudioSettingOfSampleType:(DLABAudioSampleType)type
                                                      channelCount:(uint32_t)count
                                                        sampleRate:(DLABAudioSampleRate)rate
                                                             error:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Video
/* =================================================================================== */

/**
 Wrapper of IDeckLinkOutput::IsScheduledPlaybackRunning
 
 @param error Error description if failed
 @return Query result in NSNumber<BOOL>* form, or NULL if failed.
 */
- (nullable NSNumber*) isScheduledPlaybackRunningWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::SetScreenPreviewCallback and CreateCocoaScreenPreview()
 
 @param parentView Parent NSView for preview output.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) setOutputScreenPreviewToView:(nullable NSView*)parentView
                                error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::EnableVideoOutput
 
 @param setting
 Output Video Setting created by createOutputVideoSettingOfDisplayMode:pixelFormat:outputFlag:supportedAs:error:
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableVideoOutputWithVideoSetting:(DLABVideoSetting*)setting
                                     error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::EnableVideoOutput
 
 @param setting Output Video Setting created by createOutputVideoSettingOfDisplayMode:pixelFormat:outputFlag:supportedAs:error:
 @param connection Specify DLABVideoConnection for output
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableVideoOutputWithVideoSetting:(DLABVideoSetting*)setting
                              onConnection:(DLABVideoConnection)connection
                                     error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::DisableVideoOutput
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) disableVideoOutputWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::DisplayVideoFrameSync
 
 @param pixelBuffer CVPixelBufferRef for output
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) instantPlaybackOfPixelBuffer:(CVPixelBufferRef)pixelBuffer
                                error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::ScheduleVideoFrame
 
 @param pixelBuffer CVPixelBufferRef for output
 @param displayTime time at which to display the frame in timeScale units
 @param frameDuration duration for which to display the frame in timeScale units
 @param timeScale time scale for displayTime and displayDuration
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) schedulePlaybackOfPixelBuffer:(CVPixelBufferRef)pixelBuffer
                                atTime:(NSInteger)displayTime
                              duration:(NSInteger)frameDuration
                           inTimeScale:(NSInteger)timeScale
                                 error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::ScheduleVideoFrame with Timecode support
 
 @param pixelBuffer CVPixelBufferRef for output
 @param displayTime time at which to display the frame in timeScale units
 @param frameDuration duration for which to display the frame in timeScale units
 @param timeScale time scale for displayTime and displayDuration
 @param setting Output Timecode Setting to attach
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) schedulePlaybackOfPixelBuffer:(CVPixelBufferRef)pixelBuffer
                                atTime:(NSInteger)displayTime
                              duration:(NSInteger)frameDuration
                           inTimeScale:(NSInteger)timeScale
                       timecodeSetting:(DLABTimecodeSetting*)setting
                                 error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::GetBufferedVideoFrameCount
 
 @param error Error description if failed
 @return The number of frames queued, or NULL if failed.
 */
- (nullable NSNumber*) getBufferedVideoFrameCountWithError:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Audio
/* =================================================================================== */

/**
 Wrapper of IDeckLinkOutput::EnableAudioOutput
 
 @param setting Output Audio Setting created by createOutputAudioSettingOfSampleType:channelCount:sampleRate:error:
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableAudioOutputWithAudioSetting:(DLABAudioSetting*)setting
                                     error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::EnableAudioOutput
 
 @param setting Output Audio Setting created by createOutputAudioSettingOfSampleType:channelCount:sampleRate:error:
 @param audioOutputSwitch Specify DLABAudioOutputSwitch for output
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableAudioOutputWithAudioSetting:(DLABAudioSetting*)setting
                                  onSwitch:(DLABAudioOutputSwitch)audioOutputSwitch
                                     error:(NSError * _Nullable * _Nullable)error;

/**
 Wrappper of IDeckLinkOutput::DisableAudioOutput
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) disableAudioOutputWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::WriteAudioSamplesSync using AudioBufferList
 
 Audio channel samples must be interleaved into a sample frame and sample frames must be contiguous.
 @param audioBufferList audioBufferList containing audio sample frames.
 @param sampleFrameWritten Actual number of sample frames scheduled.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) instantPlaybackOfAudioBufferList:(AudioBufferList*)audioBufferList
                             writtenCount:(NSUInteger*)sampleFrameWritten
                                    error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::WriteAudioSamplesSync using CMBlockBuffer
 
 Audio channel samples must be interleaved into a sample frame and sample frames must be contiguous.
 @param blockBuffer CMBlockBuffer containing audio sample frames.
 @param byteOffset byteOffset of buffer.
 @param sampleFrameWritten Actual number of sample frames scheduled.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) instantPlaybackOfAudioBlockBuffer:(CMBlockBufferRef)blockBuffer
                                    offset:(size_t)byteOffset
                              writtenCount:(NSUInteger*)sampleFrameWritten
                                     error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::BeginAudioPreroll
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) beginAudioPrerollWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::EndAudioPreroll
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) endAudioPrerollWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::ScheduleAudioSamples using AudioBufferList
 
 @param audioBufferList audioBufferList containing audio sample frames.
 
 Audio channel samples must be interleaved into a sample frame and sample frames must be contiguous.
 @param streamTime Time for audio playback in units of timeScale.
 To queue samples to play back immediately after currently buffered samples both streamTime
 and timeScale may be set to zero when using DLABAudioOutputStreamTypeContinuous
 @param timeScale Time scale for the audio stream.
 @param sampleFramesWritten Actual number of sample frames scheduled.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) schedulePlaybackOfAudioBufferList:(AudioBufferList*)audioBufferList
                                    atTime:(NSInteger)streamTime
                               inTimeScale:(NSInteger)timeScale
                              writtenCount:(NSUInteger*)sampleFramesWritten
                                     error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::ScheduleAudioSamples using CMBlockBuffer
 
 Audio channel samples must be interleaved into a sample frame and sample frames must be contiguous.
 @param blockBuffer CMBlockBuffer containing audio sample frames.
 @param byteOffset byteOffset of buffer.
 @param streamTime Time for audio playback in units of timeScale.
 To queue samples to play back immediately after currently buffered samples both streamTime
 and timeScale may be set to zero when using DLABAudioOutputStreamTypeContinuous
 @param timeScale Time scale for the audio stream.
 @param sampleFramesWritten Actual number of sample frames scheduled.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) schedulePlaybackOfAudioBlockBuffer:(CMBlockBufferRef)blockBuffer
                                     offset:(size_t)byteOffset
                                     atTime:(NSInteger)streamTime
                                inTimeScale:(NSInteger)timeScale
                               writtenCount:(NSUInteger*)sampleFramesWritten
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::GetBufferedAudioSampleFrameCount
 
 @param error Error description if failed
 @return Number of audio frames currently buffered, or NULL if failed.
 */
- (nullable NSNumber*) getBufferedAudioSampleFrameCountWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::FlushBufferedAudioSamples
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) flushBufferedAudioSamplesWithError:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Stream
/* =================================================================================== */

/**
 Wrapper of IDeckLinkOutput::StartScheduledPlayback
 
 @param startTime Time at which the playback starts in units of timeScale
 @param timeScale Time scale for playbackStartTime and playbackSpeed
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) startScheduledPlaybackAtTime:(NSUInteger)startTime
                          inTimeScale:(NSUInteger)timeScale
                                error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::StopScheduledPlayback
 
 NOTE: This method stops stream immediately.
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) stopScheduledPlaybackWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::StopScheduledPlayback
 
 @param timeScale Time scale for stopPlaybackAtTime and actualStopTime.
 Specify 0 to stop immediately
 @param stopPlayBackAtTime Playback time at which to stop in units of timeScale.
 Specify 0 to stop immediately.
 @param actualStopTime Playback time at which playback actually stopped in units of timeScale.
 Specify NULL to stop immediately
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) stopScheduledPlaybackInTimeScale:(NSInteger)timeScale
                                   atTime:(NSInteger)stopPlayBackAtTime
                         actualStopTimeAt:(nullable NSInteger*)actualStopTime
                                    error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::GetScheduledStreamTime
 
 @param timeScale Time scale for elapsedTimeSinceSchedulerBegan
 @param streamTime Frame time
 @param playbackSpeed Scheduled playback speed
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) getScheduledStreamTimeInTimeScale:(NSInteger)timeScale
                                streamTime:(NSInteger*)streamTime
                             playbackSpeed:(double*)playbackSpeed
                                     error:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Clock
/* =================================================================================== */

/**
 Wrapper of IDeckLinkOutput::GetReferenceStatus
 
 @param referenceStatus A bit-mask of the reference status. See DLABReferenceStatus for more details.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) getReferenceStatus:(DLABReferenceStatus*)referenceStatus
                      error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkOutput::GetHardwareReferenceClock
 
 @param timeScale Desired time scale
 @param hardwareTime Hardware reference time (in units of desiredTimeScale)
 @param timeInFrame Time in frame (in units of desiredTimeScale)
 @param ticksPerFrame Number of ticks for a frame (in units of desiredTimeScale)
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) getOutputHardwareReferenceClockInTimeScale:(NSInteger)timeScale
                                       hardwareTime:(NSInteger*)hardwareTime
                                        timeInFrame:(NSInteger*)timeInFrame
                                      ticksPerFrame:(NSInteger*)ticksPerFrame
                                              error:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Keying
/* =================================================================================== */

/**
 Wrapper of IDeckLinkKeyer::Enable for Internal Keying
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableKeyerAsInternalWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkKeyer::Enable for External Keying
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableKeyerAsExternalWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkKeyer::SetLevel
 
 @param level The level that the image is to be blended onto the frame.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) updateKeyerLevelWith:(uint8_t)level error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkKeyer::RampUp
 
 @param numFrames  number of frames that the image is progressively blended in.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) updateKeyerRampUpWith:(uint32_t)numFrames error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkKeyer::RampDown
 
 @param numFrames The number of frames that the image is progressively blended out.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) updateKeyerRampDownWith:(uint32_t)numFrames error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkKeyer::Disable
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) disableKeyerWithError:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: - Input (public)
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

@interface DLABDevice (Input)

/* =================================================================================== */
// MARK: Setting
/* =================================================================================== */

/**
 Convenience constructer for Input Video Setting
 
 @param mode Video stream categoly (i.e. DLABDisplayModeNTSC, DLABDisplayModeHD1080i5994)
 @param format Raw pixel format type (i.e. DLABPixelFormat8BitYUV, DLABPixelFormat8BitBGRA)
 @param videoInputFlag Additional flag of video input (i.e. DLABVideoInputFlagEnableFormatDetection)
 @param error Error description if failed.
 @return Input Video Setting Object.
 */
- (nullable DLABVideoSetting*)createInputVideoSettingOfDisplayMode:(DLABDisplayMode)mode
                                                       pixelFormat:(DLABPixelFormat)format
                                                         inputFlag:(DLABVideoInputFlag)videoInputFlag
                                                             error:(NSError * _Nullable * _Nullable)error;

/**
 Convenience constructer for Input Video Setting
 
 @param displayMode Video stream categoly (i.e. DLABDisplayModeNTSC, DLABDisplayModeHD1080i5994)
 @param pixelFormat Raw pixel format type (i.e. DLABPixelFormat8BitYUV, DLABPixelFormat8BitBGRA)
 @param videoInputFlag Additional flag of video input (i.e. DLABVideoInputFlagEnableFormatDetection)
 @param videoConnection Video connection types
 @param supportedVideoModeFlag Flags to describe supported video mode
 @param error Error description if failed.
 @return Input Video Setting Object.
 */
- (nullable DLABVideoSetting*)createInputVideoSettingOfDisplayMode:(DLABDisplayMode)displayMode
                                                       pixelFormat:(DLABPixelFormat)pixelFormat
                                                         inputFlag:(DLABVideoInputFlag)videoInputFlag
                                                        connection:(DLABVideoConnection)videoConnection
                                                 supportedModeFlag:(DLABSupportedVideoModeFlag)supportedVideoModeFlag
                                                             error:(NSError * _Nullable * _Nullable)error;

/**
 Convenience constructer for Input Audio Setting
 
 @param type BitsPerSample. Either 16 or 32 are supported.
 @param count Number of audio channel. 1 for Mono, 2 for Stereo. 16 max for discrete.
 @param rate Sample frame rate. Only 48000 Hz is supported.
 @param error Error description if failed.
 @return Input Audio Setting object.
 */
- (nullable DLABAudioSetting*)createInputAudioSettingOfSampleType:(DLABAudioSampleType)type
                                                     channelCount:(uint32_t)count
                                                       sampleRate:(DLABAudioSampleRate)rate
                                                            error:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Video
/* =================================================================================== */

/**
 Wrapper of IDeckLinkInput::SetScreenPreviewCallback and CreateCocoaScreenPreview()
 
 @param parentView Parent NSView for preview input.
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) setInputScreenPreviewToView:(nullable NSView*)parentView
                               error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::EnableVideoInput
 
 @param setting Input Video Setting created by
 createInputVideoSettingOfDisplayMode:pixelFormat:inputFlag:supportedAs:error:
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableVideoInputWithVideoSetting:(DLABVideoSetting*)setting
                                    error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::EnableVideoInput
 
 @param setting Input Video Setting created by
 createInputVideoSettingOfDisplayMode:pixelFormat:inputFlag:supportedAs:error:
 @param connection Specify DLABVideoConnection for input
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableVideoInputWithVideoSetting:(DLABVideoSetting*)setting
                             onConnection:(DLABVideoConnection)connection
                                    error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::GetAvailableVideoFrameCount
 
 @param error Error description if failed
 @return The number of available input frames, or NULL if failed.
 */
- (nullable NSNumber*) getAvailableVideoFrameCountWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::DisableVideoInput
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) disableVideoInputWithError:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Audio
/* =================================================================================== */

/**
 Wrapper of IDeckLinkInput::EnableAudioInput
 
 @param setting Input Audio Setting created by
 createInputAudioSettingOfSampleType:channelCount:sampleRate:error:
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableAudioInputWithSetting:(DLABAudioSetting*)setting
                               error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::EnableAudioInput
 
 @param setting Input Audio Setting created by
 createInputAudioSettingOfSampleType:channelCount:sampleRate:error:
 @param connection Specify DLABAudioConnection for input
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) enableAudioInputWithSetting:(DLABAudioSetting*)setting
                        onConnection:(DLABAudioConnection)connection
                               error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::DisableAudioInput
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) disableAudioInputWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::GetAvailableAudioSampleFrameCount
 
 @param error Error description if failed
 @return The number of buffered audio frames currently available, or NULL if failed.
 */
- (nullable NSNumber*) getAvailableAudioSampleFrameCountWithError:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Stream
/* =================================================================================== */

/**
 Wrapper of IDeckLinkInput::StartStreams
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) startStreamsWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::StopStreams
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) stopStreamsWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::FlushStreams
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) flushStreamsWithError:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkInput::PauseStreams
 
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) pauseStreamsWithError:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: Clock
/* =================================================================================== */

/**
 Wrapper of IDeckLinkInput::GetHardwareReferenceClock
 
 @param timeScale Desired time scale
 @param hardwareTime Hardware reference time
 @param timeInFrame Time in frame (in units of desired TimeScale)
 @param ticksPerFrame Number of ticks for a frame (in units of desired TimeScale)
 @param error Error description if failed
 @return YES if no error, NO if failed
 */
- (BOOL) getInputHardwareReferenceClockInTimeScale:(NSInteger)timeScale
                                      hardwareTime:(NSInteger*)hardwareTime
                                       timeInFrame:(NSInteger*)timeInFrame
                                     ticksPerFrame:(NSInteger*)ticksPerFrame
                                             error:(NSError * _Nullable * _Nullable)error;

/* =================================================================================== */
// MARK: HDMIInputEDID
/* =================================================================================== */

/**
 Wrapper of IDeckLinkHDMIInputEDID::GetInt
 
 @param hdmiInputEDID DLABDeckLinkHDMIInputEDID
 @param error Error description if failed.
 @return Query result in NSNumber<int64_t>* form.
 */
- (nullable NSNumber*) intValueForHDMIInputEDID:(DLABDeckLinkHDMIInputEDID) hdmiInputEDID
                                          error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkHDMIInputEDID::SetInt
 
 @param value NSInteger value
 @param hdmiInputEDID DLABDeckLinkHDMIInputEDID
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) setIntValue:(NSInteger)value
    forHDMIInputEDID:(DLABDeckLinkHDMIInputEDID) hdmiInputEDID
               error:(NSError * _Nullable * _Nullable)error;

/**
 Wrapper of IDeckLinkHDMIInputEDID::WriteToEDID
 
 @param error Error description if failed.
 @return YES if no error, NO if failed
 */
- (BOOL) writeToHDMIInputEDIDWithError:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: - profile (public)
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

@interface DLABDevice (Profile)

/**
 Array of available DLABProfileAttributes.
 
 @param error Error description if failed.
 @return Array of DLABProfileAttributes.
 */
- (nullable NSArray<DLABProfileAttributes*>*) availableProfileAttributesWithError:(NSError * _Nullable * _Nullable)error;

/**
 Activate specified DLABProfile.
 
 @param targetProfileID profileID to activate in NSNumber* form.
 @param error Error description if failed.
 @return YES if success, NO if failed.
 */
- (BOOL) activateProfile:(NSNumber*)targetProfileID error:(NSError * _Nullable * _Nullable)error;

/**
 Query if specified DLABProfile is active or not.
 
 @param targetProfileID profileID to verify in NSNumber* form.
 @param error Error description if failed.
 @return @YES if active, @NO if inactive, in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*)checkRunningProfile:(NSNumber*)targetProfileID error:(NSError * _Nullable * _Nullable)error;

/**
 Activate DLABProfile associated with DLABProfileAttributes.
 @param attributes DLABProfileAttributes to activate
 @param error Error description if failed.
 @return YES if success, NO if failed.
 */
- (BOOL) activateProfileUsingAttributes:(DLABProfileAttributes*)attributes error:(NSError * _Nullable * _Nullable)error;

/**
 Query if DLABProfile associated with DLABProfileAttributes is active or not.
 
 @param attributes DLABProfileAttributes to verify
 @param error Error description if failed.
 @return @YES if active, @NO if inactive, in NSNumber<BOOL>* form.
 */
- (nullable NSNumber*)checkRunningProfileUsingAttributes:(DLABProfileAttributes*)attributes error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END
