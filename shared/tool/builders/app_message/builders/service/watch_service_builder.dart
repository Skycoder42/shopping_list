import 'dart:io';

import '../../model/app_message_config.dart';
import 'watch_header_writer.dart';
import 'watch_source_writer.dart';

class WatchServiceBuilder() {
  Future<void> build(AppMessageConfig config) async {
    final dataDir = Directory(config.watchOut);
    await dataDir.create(recursive: true);

    final servicesDir = await Directory.fromUri(dataDir.uri.resolve('services'))
        .create();

    final headerWriter = WatchHeaderWriter();
    final sourceWriter = WatchSourceWriter();

    await headerWriter.writeHeader(servicesDir, config);
    await sourceWriter.writeSource(servicesDir, config);
  }
}
