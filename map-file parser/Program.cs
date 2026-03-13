using System.Text.RegularExpressions;

var inputFiles = args.Length > 0
    ? args.Select(p => Path.GetFullPath(p)).ToList()
    : Directory.GetFiles(Environment.CurrentDirectory, "*.map").OrderBy(p => p).ToList();

var existingFiles = inputFiles.Where(File.Exists).ToList();
if (existingFiles.Count == 0)
{
    Console.Error.WriteLine("Keine gueltigen .map Dateien gefunden.");
    return 1;
}

// Matches:
// "A0": ... 0x400
// "P3-P5", part 1 of 2: ... 0x62b5
var sectionRegex = new Regex(
    "^\\s*\"(?<name>[^\"]+)\"(?:,\\s*part\\s+\\d+\\s+of\\s+\\d+)?:\\s+(?<size>0x[0-9A-Fa-f']+)\\s*$",
    RegexOptions.Compiled);

foreach (var file in existingFiles)
{
    var totals = new SortedDictionary<string, long>(StringComparer.Ordinal);

    try
    {
        foreach (var line in File.ReadLines(file))
        {
            var match = sectionRegex.Match(line);
            if (!match.Success)
            {
                continue;
            }

            var sectionName = match.Groups["name"].Value;
            var sizeToken = match.Groups["size"].Value.Replace("'", string.Empty);
            var size = Convert.ToInt64(sizeToken, 16);

            if (totals.TryGetValue(sectionName, out var current))
            {
                totals[sectionName] = current + size;
            }
            else
            {
                totals[sectionName] = size;
            }
        }
    }
    catch (Exception ex)
    {
        Console.Error.WriteLine($"Fehler beim Lesen von {file}: {ex.Message}");
        return 1;
    }

    Console.WriteLine($"Datei: {Path.GetFileName(file)}");

    if (totals.Count == 0)
    {
        Console.WriteLine("Keine passenden Sektionen gefunden.");
        Console.WriteLine(new string('-', 72));
        continue;
    }

    var grandTotal = totals.Values.Sum();
    var sectionHeader = "Sektion";
    var decHeader = "Bytes (Dez)";
    var hexHeader = "Bytes (Hex)";

    var nameWidth = Math.Max(sectionHeader.Length, totals.Keys.Max(k => k.Length));
    var decWidth = Math.Max(decHeader.Length, totals.Values.Max(v => v.ToString().Length));
    var hexWidth = Math.Max(hexHeader.Length, totals.Values.Max(v => FormatHex(v).Length));

    var header =
        sectionHeader.PadRight(nameWidth) + "  " +
        decHeader.PadLeft(decWidth) + "  " +
        hexHeader.PadLeft(hexWidth);

    Console.WriteLine(header);
    Console.WriteLine(new string('-', header.Length));

    foreach (var (name, value) in totals)
    {
        Console.WriteLine(
            name.PadRight(nameWidth) + "  " +
            value.ToString().PadLeft(decWidth) + "  " +
            FormatHex(value).PadLeft(hexWidth));
    }

    Console.WriteLine(new string('-', header.Length));
    Console.WriteLine(
        "SUMME".PadRight(nameWidth) + "  " +
        grandTotal.ToString().PadLeft(decWidth) + "  " +
        FormatHex(grandTotal).PadLeft(hexWidth));
    Console.WriteLine(new string('-', 72));
}

return 0;

static string FormatHex(long value) => $"0x{value:X}";
