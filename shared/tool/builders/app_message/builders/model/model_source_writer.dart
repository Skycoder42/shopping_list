import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../../model/app_message_config.dart';
import '../../model/app_message_field.dart';
import '../../util/formatting_sink.dart';
import '../../util/indented_sink.dart';

class ModelSourceWriter() {
  Future<void> writeSource(
    Directory dir,
    String name,
    AppMessage message, {
    bool vector = false,
  }) async {
    final snakeName = name.snake;
    final sourceFile = File.fromUri(dir.uri.resolve('$snakeName.c'));
    final sourceSink = await sourceFile.openWriteFormatted();
    try {
      sourceSink
        ..writeln('#include "$snakeName.h"')
        ..writeln()
        ..writeln('void ${snakeName}_release($name *this) {')
        ..indent.writeln('if (!this) {')
        ..indent.indent.writeln('return;')
        ..indent.writeln('}');

      for (final MapEntry(key: fieldName, value: field) in message.entries) {
        switch (field) {
          case AppMessageStringField():
            sourceSink.indent.writeln(
              'free((char*)(uintptr_t)this->$fieldName);',
            );
          case AppMessageModelField(:final name):
            sourceSink.indent.writeln(
              '${name.snake}_release(&(this->$fieldName));',
            );
          default:
            break;
        }
      }

      sourceSink
        ..indent.writeln('memset(this, 0, sizeof($name));')
        ..writeln('}')
        ..writeln()
        ..writeln('void ${snakeName}_move($name *dest, $name *src) {')
        ..indent.writeln('ASSERT(src && dest && src != dest);')
        ..indent.writeln('${snakeName}_release(dest);')
        ..indent.writeln('memcpy(dest, src, sizeof($name));')
        ..indent.writeln('memset(src, 0, sizeof($name));')
        ..writeln('}')
        ..writeln();

      if (vector) {
        sourceSink
          ..writeln(
            'VEC_DEFINE($name, ${snakeName}_vector, ${snakeName}_release)',
          )
          ..writeln();
      }
    } finally {
      await sourceSink.flush();
      await sourceSink.close();
    }
  }
}
