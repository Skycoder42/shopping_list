import 'dart:io';

import 'package:checked_yaml/checked_yaml.dart';

import 'builders/model/watch_model_builder.dart';
import 'builders/service/watch_service_builder.dart';
import 'model/app_message_config.dart';

void main(List<String> args) async {
  final inputFile = File(args.isEmpty ? 'lib/src/protocol.yaml' : args.single);

  final appMessageConfigYaml = await inputFile.readAsString();
  final appMessageConfig = checkedYamlDecode(
    appMessageConfigYaml,
    AppMessageConfig.fromYaml,
    sourceUrl: inputFile.uri,
  );

  final watchModelBuilder = WatchModelBuilder();
  final watchServiceBuilder = WatchServiceBuilder();

  await watchModelBuilder.build(appMessageConfig);
  await watchServiceBuilder.build(appMessageConfig);
}
