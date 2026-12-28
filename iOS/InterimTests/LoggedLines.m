#import "LoggedLines.h"

#import <OSLog/OSLog.h>

static NSString* const      PREFIX             = @"Interim: ";
static const NSTimeInterval BETWEEN_THE_CLOCKS = 1;
static const NSTimeInterval LIMIT              = 10;
static const NSTimeInterval TRY_SECONDS        = 0.1;

@implementation LoggedLines

+ (BOOL)shows:(NSString*)text after:(NSDate*)start {
  OSLogStore* store = [OSLogStore storeWithScope:OSLogStoreCurrentProcessIdentifier error:nil];
  for (OSLogEntry* entry in [store entriesEnumeratorWithOptions:0 position:[store positionWithDate:start] predicate:nil error:nil]) {
    if ([entry.composedMessage hasPrefix:PREFIX] && [entry.composedMessage containsString:text] && [entry.date compare:start] != NSOrderedAscending) {
      return YES;
    }
  }
  return NO;
}

+ (BOOL)show:(NSString*)text since:(NSDate*)start {
  NSDate* const aLittleBefore = [start dateByAddingTimeInterval:-BETWEEN_THE_CLOCKS];
  NSDate* const giveUp        = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while (![self shows:text after:aLittleBefore]) {
    if (giveUp.timeIntervalSinceNow < 0) {
      return NO;
    }
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  return YES;
}

@end
