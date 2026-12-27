import 'dart:io';

import 'package:checked_yaml/checked_yaml.dart';

import 'builders/watch_model_builder.dart';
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
  await watchModelBuilder.build(appMessageConfig);
}
