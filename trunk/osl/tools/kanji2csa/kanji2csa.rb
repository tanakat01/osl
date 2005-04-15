#!/usr/local/bin/ruby

PtypeConvert = {
  " ・" => " * ",
  "玉" => "OU",
  "金" => "KI",
  "銀" => "GI",
  "桂" => "KE",
  "香" => "KY",
  "歩" => "FU",
  "龍" => "RY",
  "馬" => "UM"
}

while !STDIN.eof?
  line = STDIN.readline
  if line.match('|(.+)|', banmen)
    print banmen
  end
  print line
end
