//
//  SRConnection.h
//  SignalR
//
//  Created by Alex Billingsley on 10/17/11.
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
#if TARGET_OS_IOS
#import <UIKit/UIKit.h>
#endif
#import "SRConnectionDelegate.h"
#import "SRConnectionInterface.h"
#import "SRConnectionState.h"

@class SRConnection;

NS_ASSUME_NONNULL_BEGIN

typedef void (^SRConnectionStartedBlock)(void);
typedef void (^SRConnectionReceivedBlock)(id _Nullable);
typedef void (^SRConnectionErrorBlock)(NSError *);
typedef void (^SRConnectionClosedBlock)(void);
typedef void (^SRConnectionReconnectingBlock)(void);
typedef void (^SRConnectionReconnectedBlock)(void);
typedef void (^SRConnectionStateChangedBlock)(connectionState);
typedef void (^SRConnectionConnectionSlowBlock)(void);

@interface SRConnection : NSObject <SRConnectionInterface>

///-------------------------------
/// @name Properties
///-------------------------------

@property (copy) SRConnectionStartedBlock _Nullable started;
@property (copy) SRConnectionReceivedBlock _Nullable received;
@property (copy) SRConnectionErrorBlock _Nullable error;
@property (copy) SRConnectionClosedBlock _Nullable closed;
@property (copy) SRConnectionReconnectingBlock _Nullable reconnecting;
@property (copy) SRConnectionReconnectedBlock _Nullable reconnected;
@property (copy) SRConnectionStateChangedBlock _Nullable stateChanged;
@property (copy) SRConnectionConnectionSlowBlock _Nullable connectionSlow;

@property (nonatomic, weak) id<SRConnectionDelegate> delegate;

///-------------------------------
/// @name Initializing an SRConnection Object
///-------------------------------

+ (instancetype)connectionWithURLString:(NSString *)URL;
+ (instancetype)connectionWithURLString:(NSString *)url queryString:(NSDictionary * _Nullable)queryString;
- (instancetype)initWithURLString:(NSString *)url;
- (instancetype)initWithURLString:(NSString *)url queryString:(NSDictionary * _Nullable)queryString;

///-------------------------------
/// @name Connection Management
///-------------------------------

- (void)start;
- (void)start:(id <SRClientTransportInterface>)transport;
- (void)stop:(NSNumber *)timeout;
- (void)didClose;

///-------------------------------
/// @name Sending Data
///-------------------------------

- (NSString * _Nullable)onSending;

///-------------------------------
/// @name Preparing Requests
///-------------------------------

 /**
  * Adds an HTTP header to the receiver’s HTTP header dictionary.
  *
  * @param value The value for the header field.
  * @param field the name of the header field.
  **/
- (void)addValue:(NSString *)value forHTTPHeaderField:(NSString *)field;

@end

NS_ASSUME_NONNULL_END
