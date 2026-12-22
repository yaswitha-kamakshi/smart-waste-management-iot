% ThingSpeak MATLAB Analysis: hours until full
channelID = 0000000;  readKey = 'YOUR_READ_KEY';
[level, t] = thingSpeakRead(channelID, 'Fields', 1, 'NumPoints', 60, 'ReadKey', readKey);
ok = ~isnan(level); level = level(ok); t = t(ok);
k = find([true; diff(level) < -20], 1, 'last');   % start after last emptying
level = level(k:end); t = t(k:end);
if numel(level) < 2, disp('Not enough data'); return; end
p = polyfit(hours(t - t(1)), level, 1);
if p(1) <= 0, disp('Not filling'); else
  fprintf('Full in %.1f hours\n', max(0, 100 - level(end)) / p(1)); end
