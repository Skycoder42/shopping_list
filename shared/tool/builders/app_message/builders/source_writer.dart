import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../model/app_message_config.dart';
import '../model/app_message_field.dart';
import '../util/formatting_sink.dart';
import '../util/indented_sink.dart';

class SourceWriter() {
  Future<void> writeSource(
    Directory dir,
    String name,
    AppMessage message,
  ) async {
    final snakeName = name.snake;
    final sourceFile = File.fromUri(dir.uri.resolve('$snakeName.c'));
    final sourceSink = await sourceFile.openWriteFormatted();
    try {
      sourceSink
        ..writeln('#include "$snakeName.h"')
        ..writeln()
        ..writeln('void ${snakeName}_free($name *this) {')
        ..indent.writeln('if (!this) {')
        ..indent.indent.writeln('return;')
        ..indent.writeln('}');

      for (final MapEntry(key: fieldName, value: field) in message.entries) {
        if (field case AppMessageStringField()) {
          sourceSink.indent.writeln('free(this->$fieldName);');
        }
      }

      sourceSink
        ..writeln('}')
        ..writeln()
        ..writeln('VEC_DEFINE($name, ${snakeName}_vector, ${snakeName}_free)');
    } finally {
      await sourceSink.flush();
      await sourceSink.close();
    }
  }
}
