# Historical Nuremberg Great Clock — history and practice

[Reference manual](GUIDE.pdf) · [Calculation model](MODEL.md) · [Validation](VALIDATION.md)

- [Listening to the Great Clock](#article-41)
- [Taking a city clock abroad](#article-39)
- [The hour of sunrise](#article-43)
- [When evening ended the day](#article-46)
- [A Roman hour in summer](#article-45)
- [Time on a clay tablet](#article-51)
- [Annotated sources](#annotated-sources)

<a id="article-41"></a>

## Listening to the Great Clock

> At midnight a Nuremberg resident might hear eight strokes at Christmas and four in summer. The bell told listeners how far the night had advanced. Six strokes at midnight belonged to the seasons when darkness and daylight shared the day equally. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24)

| Date or term | Context |
|---|---|
| Fourteenth century | The practice of counting daylight and darkness separately is already documented. St Sebald and St Lorenz were central to the audible distribution of city time. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) |
| The tower network | Signals began at St Sebald, followed by St Lorenz, the Laufer Schlagturm and the White Tower. The order gave other keepers a reference. A seasonally changing rule could reach people without a dial in view. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) |
| Late fifteenth century | The city commissioned astronomer Bernhard Walther to correct the schedule. Sixteen changes spread evenly over the year could not follow the long pauses in day length near the solstices. [(2)](https://www.nuernberg.de/imperia/md/stadtarchiv/dokumente/norica_3_2007.pdf#page=76) |
| 1567 | Hans Tucher’s folding dial shows that readers had reason to translate between a civic convention and the two continuous counts from sunrise and sunset. All three could be carried together. [(3)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=78399) |
| 1806 | Nuremberg abolished the Great Clock system. The old expressions continued to matter for interpreting earlier building accounts and chronicles. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) [(4)](https://www.handschriftenzentren.de/materialien/grotefend/g_s.htm) |

### Who kept the keeper on time?

The Germanisches Nationalmuseum records a mechanism found in St Sebald’s north tower. The keeper used a clock to give the city its quarter-hour signals. The catalogue also records replaced parts and problems of interpretation. The surviving object, the ringing instructions and a recorded hour each tell us something different about the work. [(5)](https://objektkatalog.gnm.de/wisski/navigate/66987/view)

### The sixteen changes in this reconstruction

The program projects a 1488 schedule onto Gregorian month and day. The nine-day adjustment is already included. Read each row as successive effective dates and the corresponding new numbers of daytime hours. These recurring dates are the project’s conversion convention. [(2)](https://www.nuernberg.de/imperia/md/stadtarchiv/dokumente/norica_3_2007.pdf#page=76)

| Date or term | Context |
|---|---|
| January to March | 16 January gives 9 hours, 6 February gives 10, 23 February gives 11 and 12 March gives 12. |
| March to May | 28 March gives 13 hours, 14 April gives 14, 2 May gives 15 and 24 May gives 16. |
| July to September | 20 July gives 15 hours, 11 August gives 14, 29 August gives 13 and 14 September gives 12. |
| October to November | 1 October gives 11 hours, 17 October gives 10, 5 November gives 9 and 25 November gives 8. The winter rule continues into January. |

### Reading a changeover

On 23 May a fifteen-hour day ends at 19:30 apparent time. At 03:30 on 24 May eight hours have elapsed since that signal. The new day starts at 04:00, half an hour earlier than the preceding morning. Midnight does not restart the night count. The provider always uses 11.0767° east, even for a reader in another country.

### What a written hour means

A phrase counting down towards night can refer to an hour still to come before the evening signal. A count into the night starts on its other side. Grotefend gives examples from historical German records. Establish the town, date, direction of counting and calendar of the document before translating a numeral on its own. [(4)](https://www.handschriftenzentren.de/materialien/grotefend/g_s.htm) [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19)

<a id="article-39"></a>

## Taking a city clock abroad

Related system · [Clock-Nuremberg-Solar](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Solar/blob/main/docs/GUIDE.pdf)

> What would the bells of Nuremberg sound like at the equator, or in southern Australia at Christmas? A city ordinance cannot answer that question. This modern experiment keeps the two daily counts and asks the local Sun when to start them. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19)

| Date or term | Context |
|---|---|
| Fourteenth century | Nuremberg kept separate counts for light and darkness. How late a listener stayed up after the evening signal could be expressed in hours of night, even when the evening itself moved. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) |
| Late 1480s | Bernhard Walther was asked to revise the city’s timetable. Day length changes fastest near the equinoxes. Spacing the adjustments evenly through the year had produced a poor fit. [(2)](https://www.nuernberg.de/imperia/md/stadtarchiv/dokumente/norica_3_2007.pdf#page=76) |
| 1567 | Hans Tucher fitted Nuremberg, Italian and Babylonian scales into one folding instrument. A table of latitudes and instructions for setting its string show the practical problem of moving a dial from place to place. [(3)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=78399) |
| Around 1600 | Paul Reinmann’s oval dial has a length-of-day scale running from eight to sixteen hours. It also marks the Sun’s declination using zodiac signs. A reader could follow the season as well as the hour. [(7)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=69428&Level=Detail&Sort=) |
| 1806 and after | The Nuremberg public convention ended. Its portable instruments survive as evidence of how people compared different ways of describing daylight. [(1)](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) [(8)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=99292) |

### What the modern experiment keeps

A clockmaker could cut several scales into ivory, each with its own geometry. Software can instead recalculate a scale when its owner moves. The eight-to-sixteen range links this adaptation to a particular northern European experience of winter and summer. Extending that range unchanged to other climates is a deliberate constraint of the experiment.

### Four journeys on one dial

| Date or term | Context |
|---|---|
| Near the equator | A day close to twelve hours gives a morning reset at 06:00 and an evening reset at 18:00 in apparent solar time. At noon the display has counted six hours. |
| Northern summer | A computed day of 14 hours 40 minutes rounds to fifteen hours. Its boundaries are 04:30 and 19:30. At noon the counter has run for seven and a half hours. |
| Southern winter | In July, southern Australia is on the short-day side of the cycle. A ten-hour allocation means 07:00 to 17:00. Copying a German July table would reverse the season. |
| High latitudes | An eighteen-hour day with sunrise and sunset receives sixteen hours on the dial. Where the necessary crossing disappears, the program reports N/A. A cap cannot supply an event. |

### Why dawn can move by half an hour

The model estimates solar noon, adopts an ideal horizon at a solar altitude of −0.833° and rounds the daylight allocation to the nearest whole hour. A tie rounds up. Putting half the change on each side of noon moves both boundaries by thirty minutes. Real sunrise can drift smoothly through the point where the dial jumps. Solar noon itself moves relative to a mean-time clock. [(9)](https://aa.usno.navy.mil/faq/eqtime) [(10)](https://aa.usno.navy.mil/faq/sun_approx)

### A night crossing two schedules

Suppose yesterday had fourteen hours of day and today has fifteen. Last night began at 19:00. At 04:00 nine hours of night have elapsed, even though tonight will begin at 19:30. Before dawn the program still needs yesterday’s allocation. To interpret an actual municipal record, the adjacent chapter gives the separate city timetable.

<a id="article-43"></a>

## The hour of sunrise

Related system · [Clock-Babylonian-Hours](https://github.com/Infiltrator-Projects/Clock-Babylonian-Hours/blob/main/docs/GUIDE.pdf)

> Two objects in museum catalogues carry the word Babylonian in quite different senses. A clay record from Babylon can measure an interval in time degrees. A European sundial can give the number of equal hours since sunrise. How did the same name come to describe both? [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19)

| Date or term | Context |
|---|---|
| Ancient background | Babylonian observers measured intervals before or after phenomena such as sunrise and sunset. The day began in the evening. This evidence alone cannot establish continuous use of a sunrise dial from antiquity to Renaissance Europe. [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) [(12)](https://cojs.org/calendars-_francesca_rochberg-halton_and_james_c-_vanderkam-_anchor_bible_dictionary_-ed-_david_noel_freedman-_doubleday-_new_york_1992/) |
| Medieval Europe | In a system of temporal hours the morning also begins at sunrise. Every daylight period has twelve divisions. Wider use of mechanical clocks from the fourteenth century encouraged a different convention in which an hour kept its length. [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19) |
| Nuremberg, 1567 | Hans Tucher made an ivory and brass diptych with a sunrise scale beside Italian and Nuremberg scales. Its date, maker and place are firmer evidence for the history of the European convention than its geographical nickname. [(3)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=78399) |
| Prague, about 1590 | Erasmus Habermel added paired arms to the back of a brass dial. Setting them symmetrically allowed the reader to find the length of daylight at sunset or of darkness at sunrise. [(13)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=65795&Level=&Sort=MedianDate) |

### Several names for the morning

European catalogues also use Greek hours for this sunrise count. Italian writers call its lines babiloniche. A maker could engrave several families of lines on one surface because each answered a different question about the same shadow. The labels classify methods of counting. They give little evidence about who first devised a method. [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19) [(14)](https://catalogo.museogalileo.it/approfondimento/LineeOrarie.html)

### A day with fifteen hours of light

Take an ideal summer day with sunrise at 04:30, noon at 12:00 and sunset at 19:30. Assume the preceding sunset was at 19:30 as well. These are illustrative local readings, with no clock change or appreciable daily drift.

| Date or term | Context |
|---|---|
| At 04:30 | The Babylonian counter begins at zero. An Italian scale has accumulated nine hours since yesterday’s sunset. That nine measures the length of the intervening night. |
| At 12:00 | The sunrise reading is 7 hours 30 minutes. Six of the twelve seasonal daylight hours have elapsed. A reader using a temporal scale has reached the same noon by a different division. |
| At 19:30 | The sunrise reading is fifteen. Read at this boundary, it supplies the length of the day directly. The sunset counter begins again. |
| At 23:30 | The sunrise count continues to nineteen. A sundial now has no shadow from the Sun. The digital reconstruction can carry the count through darkness. |

### The same scale in another climate

On a nine-hour winter day, noon lies only four and a half hours from sunrise. Longitude, horizon and season matter when relating a measured interval to a written appointment. A ridge may delay first direct sunlight well beyond a calculated rising. A change to daylight saving changes the civil label attached to the event.

### Tomorrow’s sunrise

The provider measures ordinary elapsed hours from the latest modelled sunrise. The next sunrise can arrive slightly more than twenty-four hours later. A brief reading above twenty-four is meaningful. A missing solar origin produces N/A. To reconstruct a historical reading, establish whether the evidence records first light, the visible Sun or a particular dial’s convention. [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19)

<a id="article-46"></a>

## When evening ended the day

Related system · [Clock-Italian-Hours](https://github.com/Infiltrator-Projects/Clock-Italian-Hours/blob/main/docs/GUIDE.pdf)

> On the inner façade of Florence Cathedral a star travels anticlockwise around Paolo Uccello’s dial. Sunset is at the bottom. A worshipper seeing the hand near the end of its circuit could judge how little daylight remained before the next evening. [(15)](https://duomo.firenze.it/en/discover/cathedral/9065/)

| Date or term | Context |
|---|---|
| Medieval towns | Bells conveyed the opening and closing of markets as well as the hours of worship. The growing use of equal hours allowed merchants to count work by the hour while retaining an evening boundary. Rural routines could follow the light and the canonical hours for much longer. [(16)](https://www.oas.inaf.it/en/loiano-astronomical-park/solar-clock-in-loiano/) |
| Florence, 1443 | Uccello painted the monumental face in Santa Maria del Fiore. Its twenty-four divisions belong to a liturgical setting. The modern star hand draws on archival work and comparisons with his other art. [(15)](https://duomo.firenze.it/en/discover/cathedral/9065/) |
| Sixteenth century | The convention travelled beyond Italy. A Dutch casket dial includes a conversion table using sunset. In Prague, Erasmus Habermel’s instrument linked sunset and sunrise counts to the length of the night and day. [(17)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=67294&Level=Detail) [(13)](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=65795&Level=&Sort=MedianDate) |
| Rome, 1798–99 | The Roman Republic replaced Italian reckoning with the French system of two twelve-hour cycles. A change in the public clock also changed whose signals governed daily activity. [(18)](https://www.cambridge.org/core/journals/modern-italy/article/ringing-in-the-papal-restoration-francesco-cancellieris-treatise-on-the-capitoline-bells-1806/6FE0F60BF573CC208B6BA0D178C24C22) |
| 1806 | Writing on the Capitoline bells, Francesco Cancellieri weighed the relative merits of Italian and transalpine time. The debate over where to start counting had become part of the argument over papal restoration. [(18)](https://www.cambridge.org/core/journals/modern-italy/article/ringing-in-the-papal-restoration-francesco-cancellieris-treatise-on-the-capitoline-bells-1806/6FE0F60BF573CC208B6BA0D178C24C22) |

### Restoring a moving boundary

A dial can survive a change of time convention. Florence’s painted face was obscured by later work before restoration revealed it again. The age of a painting, the age of its moving parts and the rule by which it is set need separate histories. [(15)](https://duomo.firenze.it/en/discover/cathedral/9065/)

### Which evening counts?

| Date or term | Context |
|---|---|
| Sunset | The Museo Galileo definition of ore italiche follows the interval from one sunset to the next. The closing hour of a traditional dial can be marked XXIV. A digital count of completed hours begins the new interval at zero. [(14)](https://catalogo.museogalileo.it/approfondimento/LineeOrarie.html) [(15)](https://duomo.firenze.it/en/discover/cathedral/9065/) |
| Half an hour later | The Roman convention described in the study of Cancellieri places the reset thirty minutes after sundown. During that half hour a sunset dial and a delayed dial still belong to different counting cycles. [(18)](https://www.cambridge.org/core/journals/modern-italy/article/ringing-in-the-papal-restoration-francesco-cancellieris-treatise-on-the-capitoline-bells-1806/6FE0F60BF573CC208B6BA0D178C24C22) |
| Across the Alps | The names Bohemian and foreign hours also occur for sunset reckoning. The contrasting name French in the Roman controversy refers to the paired twelve-hour cycles and has no connection here with decimal time. [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19) [(18)](https://www.cambridge.org/core/journals/modern-italy/article/ringing-in-the-papal-restoration-francesco-cancellieris-treatise-on-the-capitoline-bells-1806/6FE0F60BF573CC208B6BA0D178C24C22) |

### A meeting at the twenty-second hour

If the preceding sunset was at 18:15, twenty-two completed hours fall at 16:15 the following afternoon. Under the delayed convention the equivalent is 16:45. If tonight’s sunset arrives at 18:17, the first meeting starts two hours and two minutes before it. Subtracting two hours from tonight’s sunset would give a slightly different appointment.

### Why a keeper had to intervene

A mechanism can count equal hours accurately while drifting out of agreement with a moving sunset. The Bologna observatory’s historical account describes the frequent corrections this demanded. The provider takes the most recent computed sunset at the selected position. It applies no extra half hour. It lets the interval run beyond twenty-four hours if the next sunset is late and returns N/A if the origin is unavailable. [(16)](https://www.oas.inaf.it/en/loiano-astronomical-park/solar-clock-in-loiano/)

<a id="article-45"></a>

## A Roman hour in summer

Related system · [Clock-Roman-Temporal](https://github.com/Infiltrator-Projects/Clock-Roman-Temporal/blob/main/docs/GUIDE.pdf)

> When a host invited guests to dinner at a particular hour, the season mattered. A Roman summer afternoon hour could last appreciably longer than its winter counterpart. Birth times recorded for horoscopes pose the same problem for anyone converting them today. [(19)](https://isaw.nyu.edu/exhibitions/time-cosmos/introduction) [(20)](https://isaw.nyu.edu/news/the-technology-of-greco-roman-time-reckoning)

| Date or term | Context |
|---|---|
| Egypt and Greece | The division of daylight into twelve passed from Egypt into Greek practice. Ancient observers could divide the night separately. The two sets coincided in length only when light and darkness balanced. [(21)](https://www.metmuseum.org/essays/telling-time-in-ancient-egypt) [(19)](https://isaw.nyu.edu/exhibitions/time-cosmos/introduction) |
| Early Rome | Pliny says the Twelve Tables named sunrise and sunset. A public announcement of noon later depended on the Sun’s position as seen from the Senate house between two landmarks in the Forum. [(22)](https://www.attalus.org/pliny/hn7c.html) |
| 263 BCE | In a tradition Pliny attributes to Varro, a dial brought from Catina in Sicily was placed by the Rostra. Its lines disagreed with the hours at Rome. Pliny preserves more than one account of the first dial. [(22)](https://www.attalus.org/pliny/hn7c.html) |
| 164 BCE and after | Pliny dates a better dial to the censorship of Marcius Philippus. He then describes a covered water clock associated with Scipio Nasica. The public could obtain a reading when clouds blocked the Sun. [(22)](https://www.attalus.org/pliny/hn7c.html) |
| Imperial life | Public clocks, small portable dials and household calendar boards existed alongside expressions as broad as late afternoon. A precise birth hour or appointment answered a different social need from a general indication of the working day. [(19)](https://isaw.nyu.edu/exhibitions/time-cosmos/introduction) [(20)](https://isaw.nyu.edu/news/the-technology-of-greco-roman-time-reckoning) |

### The Sicilian problem

A horizontal surface at Rome meets the Sun’s path at a different angle from one at Catina. A dial designed for a single latitude carries that assumption in its lines. Surviving portable instruments show ingenious attempts to accommodate travel. [(23)](https://www.mhs.ox.ac.uk/staff/saj/roman/)

### A day and its following night

| Date or term | Context |
|---|---|
| Summer daylight | Fifteen ordinary hours divided by twelve yield a hora of 75 minutes. If the Sun rises at 04:30, hour I lasts to 05:45. Hour VI begins at 10:45 and ends at noon. |
| The smaller division | An uncia is a twelfth. Here one twelfth of the summer hora is 6 minutes 15 seconds. At 05:07:30 exactly six have elapsed within hour I. |
| A short night | Nine ordinary hours divided into four watches give 2 hours 15 minutes apiece. With sunset at 19:30, watch II starts at 21:45. At midnight watch III begins. |
| Winter daylight | With only nine hours between sunrise and sunset, each hora is 45 minutes and an uncia lasts 3 minutes 45 seconds. The same words describe a different duration. |

### Water and the calendar

A bowl that empties in a fixed interval makes a useful timer. Reading a seasonal hour from flowing water requires an additional conversion. The rate or the scale must accommodate the changing amount of daylight. The engineering history of water clocks explains why marks on the receiving vessel matter as much as the water supply. [(24)](https://mathshistory.st-andrews.ac.uk/HistTopics/Water_clocks/)

### Which division did the writer intend?

The four vigiliae belong to a convention of night duty. Other contexts divide darkness into twelve seasonal hours. The provider switches to watches at dusk, numbers the interval in progress from one and optionally shows completed twelfths during daylight. A computed crossing at −0.833° supplies the boundary. The program cannot infer which convention an author used or what a particular observer saw. [(25)](https://penelope.uchicago.edu/Thayer/E/Roman/Texts/secondary/SMIGRA%2A/Castra.html) [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19)

<a id="article-51"></a>

## Time on a clay tablet

Related system · [Clock-Babylonian-Ancient](https://github.com/Infiltrator-Projects/Clock-Babylonian-Ancient/blob/main/docs/GUIDE.pdf)

> A Babylonian scribe could specify when a ceremony should begin by giving its distance from sunrise. In an astronomical record the interval of interest might run from the setting Sun to the setting Moon. The reference event is part of the observation. [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) [(12)](https://cojs.org/calendars-_francesca_rochberg-halton_and_james_c-_vanderkam-_anchor_bible_dictionary_-ed-_david_noel_freedman-_doubleday-_new_york_1992/)

| Date or term | Context |
|---|---|
| The calendar day | The evening began a new date. The period of darkness came first, followed by daylight. A modern editor assigning a midnight-based date must often give two possible civil dates for the night alone. [(26)](https://www.cambridge.org/core/journals/iraq/article/abs/babylonian-time-reckoning/5378F293F25ADE1A4C20633C5AF159A6) [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) |
| Astronomical practice | Observers compared the horizon events of the Sun and Moon. Predicting the first visible crescent involved the angle at which the Moon’s path approached the horizon as well as elapsed time. The lunar calendar gave such measurements a public purpose. [(12)](https://cojs.org/calendars-_francesca_rochberg-halton_and_james_c-_vanderkam-_anchor_bible_dictionary_-ed-_david_noel_freedman-_doubleday-_new_york_1992/) |
| 331 BCE | The fragment BM 36390 preserves a report of a lunar eclipse associated with the night of 14 Ululu. Modern commentary identifies the night of 20–21 September. The damaged tablet and its reconstructed date illustrate how a few surviving signs can connect calendars. [(27)](https://research.vu.nl/ws/portalfiles/portal/42214221/complete%20dissertation.pdf#page=163) |
| Seleucid Babylon | BM 30617 preserves observations for the first four days of Kislim during the joint rule of two kings named Antiochus. The exact year remains in question. A record can preserve a day-by-day sequence even when its place in a reign is uncertain. [(28)](https://www.cambridge.org/core/journals/bulletin-of-the-school-of-oriental-and-african-studies/article/abs/bm-30617-an-astronomical-diary-from-the-reign-of-antiochus-and-his-son-antiochus/6F737CC19582234E2779CBE8B5D49AC9) |

### Ritual time

John Steele identifies precise time instructions in the surviving New Year festival texts. Several open the directions for particular days. The performer needed a relation to a recognisable event. Converting the interval to modern minutes is only half of the historian’s task. Identifying the event establishes where the count began. [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22)

### Two ways of measuring a night

| Date or term | Context |
|---|---|
| Watches | The night and the daylight period could each be divided into three watches. A nine-hour night then has three-hour watches. The corresponding fifteen-hour day has five-hour watches. [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) |
| Time degrees | An ideal full day contains 360 UŠ. Dividing 1,440 modern minutes by 360 gives four minutes for one time degree. Fifteen UŠ make an hour. [(29)](https://link.springer.com/article/10.1007/s00407-020-00254-z) |
| Double hours | Thirty UŠ make one bēru, equivalent to two ordinary hours. Twelve bēru span the ideal day. The length of the unit stays fixed as the seasonal watches expand and contract. [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) [(29)](https://link.springer.com/article/10.1007/s00407-020-00254-z) |

### From an interval to a display

Take sunset at 18:20. At 21:04 the elapsed interval is 164 minutes, or 41 UŠ. A scribe could express that duration as one bēru and eleven UŠ. The software numbers the current bēru from one, so it shows the second bēru with eleven UŠ completed. The apparent extra unit is the difference between naming a period and counting finished periods.

### Babylon and later Europe

The provider chooses the last computed sunset as a common origin for a modern dial. It does not force a reset after twelve bēru. A later sunset can briefly put the display in a thirteenth period. An absent origin gives N/A. The European instrument called a Babylonian-hours dial counts ordinary hours from sunrise. Using its scale to interpret the Babylonian festival text would change both the origin and the unit. [(11)](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) [(6)](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19)

## Annotated sources

1. [Astronomieweg Nürnberg · Station 24](https://www.astronomieweg-nuernberg.de/index.php?category=stationen&page=24) — Sequence of public signals, seasonal stroke counts and abolition.
2. [Stadtarchiv Nürnberg · Norica 3, p. 76](https://www.nuernberg.de/imperia/md/stadtarchiv/dokumente/norica_3_2007.pdf#page=76) — Bernhard Walther’s commission and the problem of scheduling changes in daylight.
3. [Epact, Oxford · Hans Tucher, 1567, inventory 82828](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=78399) — A folding dial with three different hour scales and a table of latitudes.
4. [Hermann Grotefend · Glossar, Zeitrechnung](https://www.handschriftenzentren.de/materialien/grotefend/g_s.htm) — Documentary examples of German expressions for hours relative to day and night.
5. [Germanisches Nationalmuseum · Clock from St Sebald](https://objektkatalog.gnm.de/wisski/navigate/66987/view) — Tower keeper’s work, provenance and uncertainties about the surviving mechanism.
6. [Epact · Time and Date, Hour Systems](https://www.mhs.ox.ac.uk/epact/article.php?ArticleID=19) — Comparative glossary of temporal, Italian, Babylonian and Nuremberg hours.
7. [Epact, Oxford · Paul Reinmann, about 1600](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=69428&Level=Detail&Sort=) — Day length and solar declination on an oval dial from Nuremberg.
8. [Epact, Oxford · Hans Troschel’s diptych dial, Nuremberg](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=99292) — A folding instrument adjustable for four latitudes.
9. [US Naval Observatory · The equation of time](https://aa.usno.navy.mil/faq/eqtime) — Sign convention and the two astronomical contributions.
10. [US Naval Observatory · Computing approximate solar coordinates](https://aa.usno.navy.mil/faq/sun_approx) — Solar longitude, right ascension and approximation limits.
11. [John Steele · Specified Moments of Time, p. 16](https://www.degruyterbrill.com/document/doi/10.1515/9783111366876/pdf#page=22) — Units of duration and their application in Babylonian festival texts.
12. [F. Rochberg-Halton and J. C. VanderKam · Calendars](https://cojs.org/calendars-_francesca_rochberg-halton_and_james_c-_vanderkam-_anchor_bible_dictionary_-ed-_david_noel_freedman-_doubleday-_new_york_1992/) — Ancient Near Eastern calendars, lunar visibility and time degrees.
13. [Epact, British Museum · Erasmus Habermel’s Prague dial](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=65795&Level=&Sort=MedianDate) — Paired arms for finding the lengths of day and night.
14. [Museo Galileo · Linee orarie](https://catalogo.museogalileo.it/approfondimento/LineeOrarie.html) — Italian terminology for the origins of equal hours.
15. [Opera di Santa Maria del Fiore · Paolo Uccello’s monumental clock](https://duomo.firenze.it/en/discover/cathedral/9065/) — The 1443 fresco, direction of the hand, liturgical use and restoration.
16. [INAF, Bologna · Solar clock in Loiano](https://www.oas.inaf.it/en/loiano-astronomical-park/solar-clock-in-loiano/) — Market time, canonical hours and the development of European dial conventions.
17. [Epact · Dutch horizontal dial, late sixteenth century](https://www.mhs.ox.ac.uk/epact/catalogue.php?ENumber=67294&Level=Detail) — An Italian-hour conversion table on a casket.
18. [Modern Italy · Ringing in the papal restoration](https://www.cambridge.org/core/journals/modern-italy/article/ringing-in-the-papal-restoration-francesco-cancellieris-treatise-on-the-capitoline-bells-1806/6FE0F60BF573CC208B6BA0D178C24C22) — Cancellieri, the Capitoline bells and the politics of changing the Roman clock.
19. [NYU, Institute for the Study of the Ancient World · Time and Cosmos](https://isaw.nyu.edu/exhibitions/time-cosmos/introduction) — Greco-Roman divisions of daylight and surviving instruments.
20. [NYU · The technology of Greco-Roman time reckoning](https://isaw.nyu.edu/news/the-technology-of-greco-roman-time-reckoning) — Birth times, invitations and the geometry of seasonal hours.
21. [Metropolitan Museum of Art · Telling Time in Ancient Egypt](https://www.metmuseum.org/essays/telling-time-in-ancient-egypt) — Stars, water clocks and the physical evidence for time measurement.
22. [Pliny, Natural History VII, 212–215 · English translation](https://www.attalus.org/pliny/hn7c.html) — Competing traditions about public time announcements and dials in Rome.
23. [History of Science Museum, Oxford · Roman portable sundials](https://www.mhs.ox.ac.uk/staff/saj/roman/) — Evidence for travellers’ latitude-dependent instruments.
24. [University of St Andrews, MacTutor · Water clocks](https://mathshistory.st-andrews.ac.uk/HistTopics/Water_clocks/) — Engineering challenges of timing intervals by water.
25. [Smith’s Dictionary of Greek and Roman Antiquities · Castra](https://penelope.uchicago.edu/Thayer/E/Roman/Texts/secondary/SMIGRA%2A/Castra.html) — Nineteenth-century synthesis of literary accounts of the four night watches.
26. [Iraq · Babylonian Time Reckoning](https://www.cambridge.org/core/journals/iraq/article/abs/babylonian-time-reckoning/5378F293F25ADE1A4C20633C5AF159A6) — Sunset, day and night in earlier scholarship on Mesopotamian records.
27. [Vrije Universiteit Amsterdam · Commentary on the diary for 331/330 BCE](https://research.vu.nl/ws/portalfiles/portal/42214221/complete%20dissertation.pdf#page=163) — Fragment BM 36390 and the lunar eclipse recorded for Ululu.
28. [Bulletin of the School of Oriental and African Studies · BM 30617](https://www.cambridge.org/core/journals/bulletin-of-the-school-of-oriental-and-african-studies/article/abs/bm-30617-an-astronomical-diary-from-the-reign-of-antiochus-and-his-son-antiochus/6F737CC19582234E2779CBE8B5D49AC9) — Edition of a short Seleucid diary with an uncertain regnal date.
29. [Archive for History of Exact Sciences · Babylonian astronomy, column Phi](https://link.springer.com/article/10.1007/s00407-020-00254-z) — Equivalence between time degrees and modern minutes.
