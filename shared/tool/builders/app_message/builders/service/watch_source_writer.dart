// ignore_for_file: lines_longer_than_80_chars for readability

import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../../model/app_message_config.dart';
import '../../util/formatting_sink.dart';
import '../../util/indented_sink.dart';

class WatchSourceWriter() {
  Future<void> writeSource(
    Directory servicesDir,
    AppMessageConfig config,
  ) async {
    final sourceFile = File.fromUri(servicesDir.uri.resolve('sync_service.c'));
    final sourceSink = await sourceFile.openWriteFormatted();
    try {
      sourceSink
        ..writeln('#include "sync_service.h"')
        ..writeln()
        ..writeln('#include "../models/constants.h"')
        ..writeln();

      _writeContext(sourceSink, config);

      sourceSink
        ..writeln()
        ..writeln(
          'static AppMessageResult _map_dict_result(DictionaryResult result);',
        )
        ..writeln(
          'static void _on_received(DictionaryIterator *iterator, void *context);',
        )
        ..writeln(
          'static void _on_dropped(AppMessageResult reason, void *context);',
        )
        ..writeln(
          'static void _on_sent(DictionaryIterator *iterator, void *context);',
        )
        ..writeln(
          'static void _on_failed(DictionaryIterator *iterator, AppMessageResult reason, void *context);',
        )
        ..writeln();

      _writeInit(sourceSink);
      _writeDeinit(sourceSink);

      for (final MapEntry(key: groupName, value: messages)
          in config.watchMessages.entries) {
        _writeGroupMethods(sourceSink, groupName, messages);
      }

      _writeMapDictResult(sourceSink);
    } finally {
      await sourceSink.flush();
      await sourceSink.close();
    }
  }

  void _writeContext(IOSink sourceSink, AppMessageConfig config) {
    sourceSink.writeln('typedef struct {');

    for (final group in config.targetGroups.keys) {
      sourceSink.indent
        ..writeln('void *${group.camel}Context;')
        ..writeln(
          'SyncService${group.pascal}Callbacks ${group.camel}Callbacks;',
        );
    }

    sourceSink.writeln('} SyncServiceContext;');
  }

  void _writeInit(IOSink sourceSink) {
    sourceSink.writeln('AppMessageResult sync_service_init(void) {');
    _writeSizeCheck(
      sourceSink,
      'appMessageMaxInboxSize',
      'APP_MESSAGE_INBOX_SIZE_MINIMUM',
      'app_message_inbox_size_maximum',
    );
    _writeSizeCheck(
      sourceSink,
      'appMessageMaxOutboxSize',
      'APP_MESSAGE_OUTBOX_SIZE_MINIMUM',
      'app_message_outbox_size_maximum',
    );
    sourceSink
      ..writeln(
        'AUTO_FREE SyncServiceContext *context = calloc(1, sizeof(SyncServiceContext));',
      )
      ..writeln('if (!context) { return APP_MSG_OUT_OF_MEMORY; }')
      ..writeln()
      ..indent.writeln(
        'AppMessageResult result = app_message_open(appMessageMaxInboxSize, appMessageMaxOutboxSize);',
      )
      ..indent.writeln('if (result != APP_MSG_OK) { return result; }')
      ..writeln()
      ..writeln('app_message_set_context(TAKE(context));')
      ..writeln('app_message_register_inbox_received(_on_received);')
      ..writeln('app_message_register_inbox_dropped(_on_dropped);')
      ..writeln('app_message_register_outbox_sent(_on_sent);')
      ..writeln('app_message_register_outbox_failed(_on_failed);')
      ..writeln()
      ..writeln('return APP_MSG_OK;')
      ..writeln('}')
      ..writeln();
  }

  void _writeSizeCheck(
    IOSink sourceSink,
    String constant,
    String minDef,
    String maxFn,
  ) => sourceSink
    ..writeln('if($constant > $minDef && $constant > $maxFn()) {')
    ..indent
    ..writeln('return APP_MSG_OUT_OF_MEMORY;')
    ..writeln('}')
    ..writeln();

  void _writeDeinit(IOSink sourceSink) {
    sourceSink
      ..writeln('void sync_service_deinit(void) {')
      ..indent.writeln('app_message_deregister_callbacks();')
      ..indent.writeln('free(app_message_set_context(NULL));')
      ..writeln('}')
      ..writeln();
  }

  void _writeGroupMethods(
    IOSink sourceSink,
    String groupName,
    AppMessageGroup messages,
  ) {
    final methodPrefix = 'sync_service_${groupName.snake}';
    final structPrefix = 'SyncService${groupName.pascal}';

    for (final messageName in messages.keys) {
      sourceSink
        ..writeln(
          'AppMessageResult ${methodPrefix}_${messageName.snake}(const ${groupName.pascal}${messageName.pascal} *message) {',
        )
        ..indent.writeln('DictionaryIterator *dict = NULL;')
        ..indent.writeln(
          'AppMessageResult result = app_message_outbox_begin(&dict);',
        )
        ..indent.writeln(
          'if (result != APP_MSG_OK || !dict) { return result == APP_MSG_OK ? APP_MSG_OUT_OF_MEMORY : result; }',
        )
        ..indent.writeln()
        ..indent.writeln(
          'DictionaryResult serializeResult = ${groupName.snake}_${messageName.snake}_serialize(dict, message);',
        )
        ..indent.writeln(
          'if (serializeResult != DICT_OK) { return _map_dict_result(serializeResult); }',
        )
        ..indent.writeln()
        ..indent.writeln('return app_message_outbox_send();')
        ..writeln('}')
        ..writeln();
    }

    sourceSink
      ..writeln(
        'bool ${methodPrefix}_register_callbacks(void *context, ${structPrefix}Callbacks callbacks) {',
      )
      ..indent.writeln(
        'SyncServiceContext *serviceContext = app_message_get_context();',
      )
      ..indent.writeln('if (!serviceContext) { return false; }')
      ..indent.writeln()
      ..indent.writeln('serviceContext->${groupName.camel}Context = context;')
      ..indent.writeln(
        'serviceContext->${groupName.camel}Callbacks = callbacks;',
      )
      ..indent.writeln('return true;')
      ..writeln('}')
      ..writeln();
  }

  void _writeMapDictResult(IOSink sourceSink) {
    sourceSink
      ..writeln(
        'static AppMessageResult _map_dict_result(DictionaryResult result) {',
      )
      ..indent.writeln('switch (result) {')
      ..indent.writeln('case DICT_OK: return APP_MSG_OK;')
      ..indent.writeln(
        'case DICT_NOT_ENOUGH_STORAGE: return APP_MSG_OUT_OF_MEMORY;',
      )
      ..indent.writeln('case DICT_INVALID_ARGS: return APP_MSG_INVALID_ARGS;')
      ..indent.writeln(
        'case DICT_INTERNAL_INCONSISTENCY: return APP_MSG_INTERNAL_ERROR;',
      )
      ..indent.writeln('default: return APP_MSG_INTERNAL_ERROR;')
      ..writeln('}')
      ..writeln('}');
  }
}
