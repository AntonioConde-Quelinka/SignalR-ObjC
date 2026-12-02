//
//  SRConnectionInterface.h
//  SignalR
//
//  Created by Alex Billingsley on 2/16/13.
//  Copyright (c) 2011 DyKnow LLC. (http://dyknow.com/)
//
//  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
//  documentation files (the "Software"), to deal in the Software without restriction, including without limitation
//  the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and
//  to permit persons to whom the Software is furnished to do so, subject to the following conditions:
//
//  The above copyright notice and this permission notice shall be included in all copies or substantial portions of
//  the Software.
//
//  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
//  THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
//  CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
//  DEALINGS IN THE SOFTWARE.
//

#import <Foundation/Foundation.h>
#import "SRConnectionState.h"

@protocol SRClientTransportInterface;
@class SRKeepAliveData;
@class SRVersion;

typedef id _Nonnull (^SRChallengeHandlerBlock) (NSURLSession * _Nullable session, NSURLSessionTask * _Nullable task, NSURLAuthenticationChallenge * _Nullable challenge, void (^ _Nullable completionHandler)(NSURLSessionAuthChallengeDisposition , NSURLCredential * _Nullable));

NS_ASSUME_NONNULL_BEGIN

@protocol SRConnectionInterface <NSObject>

///-------------------------------
/// @name Properties
///-------------------------------

@property (strong, nonatomic, readwrite) SRVersion * _Nullable protocol;
@property (strong, nonatomic, readwrite) NSNumber * transportConnectTimeout;
@property (strong, nonatomic, readwrite) SRKeepAliveData * _Nullable keepAliveData;
@property (strong, nonatomic, readwrite) NSString * _Nullable messageId;
@property (strong, nonatomic, readwrite) NSString * _Nullable groupsToken;
@property (strong, nonatomic, readonly) NSMutableDictionary * items;
@property (strong, nonatomic, readwrite) NSString * _Nullable connectionId;
@property (strong, nonatomic, readwrite) NSString * _Nullable connectionToken;
@property (strong, nonatomic, readonly) NSString * url;
@property (strong, nonatomic, readonly) NSDictionary * _Nullable queryString;
@property (assign, nonatomic, readonly) connectionState state;
@property (strong, nonatomic, readonly) id<SRClientTransportInterface> _Nullable transport;
@property (strong, nonatomic, readwrite) NSURLCredential * _Nullable credentials;
@property (strong, nonatomic, readwrite) NSMutableDictionary * headers;
@property (strong, nonatomic, readwrite) SRChallengeHandlerBlock _Nullable challengeHandler;

///-------------------------------
/// @name Internal state
///-------------------------------

- (NSString * _Nullable)onSending;//TODO: this just encapsulates connectionData. can we pull this into a getUrl like js client does?

///-------------------------------
/// @name Connection Management
///-------------------------------

- (BOOL)changeState:(connectionState)oldState toState:(connectionState)newState;
- (void)stop;
- (void)disconnect;

///-------------------------------
/// @name Sending Data
///-------------------------------

- (void)send:(id)object completionHandler:(void (^ _Nullable)(id _Nullable response, NSError * _Nullable error))block;

///-------------------------------
/// @name Receiving Data
///-------------------------------

- (void)didReceiveData:(id _Nullable)data;
- (void)didReceiveError:(NSError *)error;
- (void)willReconnect;
- (void)didReconnect;
- (void)connectionDidSlow;

///-------------------------------
/// @name Preparing Requests
///-------------------------------

- (void)updateLastKeepAlive;
- (void)prepareRequest:(NSMutableURLRequest *)request;

@end

NS_ASSUME_NONNULL_END
