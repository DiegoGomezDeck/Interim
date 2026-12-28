#import "LoggedLines.h"

#import <OSLog/OSLog.h>

static NSString* const PREFIX = @"Interim: ";

@implementation LoggedLines

+ (NSArray<NSString*>*)since:(NSDate*)start {
  OSLogStore*                store = [OSLogStore storeWithScope:OSLogStoreCurrentProcessIdentifier error:nil];
  NSMutableArray<NSString*>* lines = [NSMutableArray array];
  for (OSLogEntry* entry in [store entriesEnumeratorWithOptions:0 position:[store positionWithDate:start] predicate:nil error:nil]) {
    if ([entry.composedMessage hasPrefix:PREFIX] && [entry.date compare:start] != NSOrderedAscending) {
      [lines addObject:entry.composedMessage];
    }
  }
  return lines;
}

@end
