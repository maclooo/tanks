(() => {
  const WORDS = [
    "about","above","abuse","actor","acute","admit","adopt","adult","after","again",
    "agent","agree","ahead","alarm","album","alert","alike","alive","allow","alone",
    "along","alter","among","angel","anger","angle","angry","ankle","apple","apply",
    "arena","argue","arise","armor","aroma","aside","asset","audio","audit","avoid",
    "award","aware","badge","badly","baker","bases","basic","basis","beach","began",
    "begin","being","below","bench","birth","black","blade","blame","blind","block",
    "blood","board","boost","booth","bound","brain","brand","bread","break","breed",
    "brick","brief","bring","broad","broke","brown","brush","build","built","buyer",
    "cable","camel","candy","cargo","carry","catch","cause","cease","chain","chair",
    "chaos","charm","chart","chase","cheap","check","chest","chief","child","chunk",
    "civic","civil","claim","class","clean","clear","click","clock","close","cloud",
    "coach","coast","color","comet","coral","couch","count","court","cover","crack",
    "craft","crash","crazy","cream","crime","cross","crowd","crown","curve","cycle",
    "daily","dance","dealt","death","debug","debut","delay","depth","devil","diary",
    "dirty","doubt","dozen","draft","drama","dream","dress","drift","drink","drive",
    "drove","dying","eager","early","earth","eight","elbow","elder","elite","empty",
    "enemy","enjoy","enter","entry","equal","error","event","every","exact","exist",
    "extra","faith","false","fancy","fatal","fault","feast","fence","fever","fiber",
    "field","fifth","fifty","fight","final","first","fixed","flame","flash","fleet",
    "flesh","float","flood","floor","flour","fluid","focus","force","forge","forth",
    "forum","found","frame","frank","fraud","fresh","front","frost","fruit","fully",
    "funny","ghost","giant","given","glass","globe","glove","grace","grade","grain",
    "grand","grant","graph","grasp","grass","grave","great","green","greet","grief",
    "grill","grind","gross","group","grown","guard","guess","guest","guide","guilt",
    "happy","harsh","heart","heavy","hence","honey","honor","horse","hotel","house",
    "human","humor","hurry","ideal","image","imply","index","inner","input","issue",
    "ivory","jewel","joint","judge","juice","knife","knock","known","label","large",
    "laser","later","laugh","layer","learn","lease","least","leave","legal","lemon",
    "level","light","limit","linen","liver","local","logic","loose","lover","lower",
    "lucky","lunch","lying","magic","major","maker","march","match","maybe","mayor",
    "media","mercy","merit","metal","might","minor","minus","mixed","model","money",
    "month","moral","motor","mount","mouse","mouth","movie","music","needs","never",
    "night","noise","north","noted","novel","nurse","occur","ocean","offer","often",
    "olive","onset","opera","orbit","order","organ","other","ought","outer","owner",
    "oxide","paint","panel","paper","party","patch","pause","peace","pearl","penny",
    "phase","phone","photo","piano","piece","pilot","pitch","pixel","pizza","place",
    "plain","plane","plant","plate","plaza","plead","pluck","point","polar","pound",
    "power","press","price","pride","prime","print","prior","prize","probe","proof",
    "proud","prove","proxy","pulse","punch","pupil","queen","query","quest","queue",
    "quick","quiet","quota","quote","radar","radio","raise","rally","ranch","range",
    "rapid","ratio","reach","ready","realm","rebel","refer","reign","relax","reply",
    "rider","ridge","rifle","right","rigid","risky","rival","river","robot","rocky",
    "roman","rough","round","route","royal","rural","sadly","saint","salad","sauce",
    "scale","scare","scene","scope","score","sense","serve","seven","shade","shake",
    "shall","shame","shape","share","shark","sharp","sheep","sheer","sheet","shelf",
    "shell","shift","shine","shirt","shock","shore","short","shout","sight","silly",
    "since","sixth","sixty","skill","skull","slave","sleep","slice","slide","slope",
    "small","smart","smell","smile","smoke","snake","solar","solid","solve","sorry",
    "sound","south","space","spare","speak","speed","spend","spent","spite","split",
    "spoke","spoon","sport","spray","squad","stack","staff","stage","stain","stair",
    "stake","stale","stall","stamp","stand","stare","start","state","stays","steal",
    "steam","steel","steep","steer","stick","stiff","still","stock","stone","stood",
    "store","storm","story","stove","strip","stuck","study","stuff","style","sugar",
    "suite","sunny","super","surge","swamp","swear","sweep","sweet","swept","swift",
    "swing","sword","table","taken","taste","teach","teeth","thank","theme","thick",
    "thing","think","third","those","three","threw","throw","thumb","tiger","tight",
    "timer","tired","title","today","token","total","touch","tough","tower","toxic",
    "trace","track","trade","trail","train","trait","trash","treat","trend","trial",
    "tribe","trick","tried","troop","truck","truly","trump","trunk","trust","truth",
    "twice","twist","ultra","uncle","under","union","unite","unity","until","upper",
    "upset","urban","usage","usual","utter","valid","value","vault","video","vigor",
    "viral","virus","visit","vista","vital","vivid","vocal","voice","voter","waste",
    "watch","water","weary","weave","wedge","weigh","weird","whale","wheat","wheel",
    "where","which","while","white","whole","whose","wider","witch","woman","women",
    "world","worry","worse","worst","worth","would","wound","wrath","write","wrong",
    "wrote","yacht","yield","young","youth","zebra"
  ];

  const ROWS = ["QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"];
  const board = document.getElementById("board");
  const keyboard = document.getElementById("keyboard");
  const toast = document.getElementById("toast");
  const attempts = document.getElementById("attempts");
  const rulesModal = document.getElementById("rules-modal");
  const resultModal = document.getElementById("result-modal");

  let answer = "";
  let currentRow = 0;
  let currentGuess = "";
  let finished = false;
  let busy = false;
  let toastTimer;
  const guesses = [];
  const keyRanks = { absent: 1, present: 2, correct: 3 };
  const keyStatus = new Map();

  const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));

  function showToast(message, duration = 1800) {
    toast.textContent = message;
    toast.classList.add("visible");
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => toast.classList.remove("visible"), duration);
  }

  function buildBoard() {
    board.replaceChildren();
    for (let row = 0; row < 6; row++) {
      for (let col = 0; col < 5; col++) {
        const tile = document.createElement("div");
        tile.className = "tile";
        tile.setAttribute("role", "gridcell");
        tile.dataset.row = row;
        tile.dataset.col = col;
        board.append(tile);
      }
    }
  }

  function buildKeyboard() {
    keyboard.replaceChildren();
    ROWS.forEach((letters, rowIndex) => {
      const row = document.createElement("div");
      row.className = "key-row";
      if (rowIndex === 2) {
        row.append(makeKey("ENTER", "wide"));
      }
      for (const letter of letters) row.append(makeKey(letter));
      if (rowIndex === 2) row.append(makeKey("⌫", "wide", "BACKSPACE"));
      keyboard.append(row);
    });
  }

  function makeKey(label, extraClass = "", action = label) {
    const key = document.createElement("button");
    key.type = "button";
    key.className = "key " + extraClass;
    key.textContent = label;
    key.dataset.key = action;
    key.addEventListener("click", () => handleKey(action));
    return key;
  }

  function tileAt(row, col) {
    return board.querySelector(`.tile[data-row="${row}"][data-col="${col}"]`);
  }

  function paintCurrentRow() {
    for (let col = 0; col < 5; col++) {
      const tile = tileAt(currentRow, col);
      const letter = currentGuess[col] || "";
      tile.textContent = letter;
      tile.classList.toggle("filled", Boolean(letter));
    }
    attempts.textContent = `Попытка ${Math.min(currentRow + 1, 6)} из 6`;
  }

  function addLetter(letter) {
    if (currentGuess.length >= 5 || finished || busy) return;
    currentGuess += letter;
    paintCurrentRow();
  }

  function removeLetter() {
    if (!currentGuess.length || finished || busy) return;
    currentGuess = currentGuess.slice(0, -1);
    paintCurrentRow();
  }

  async function validateWord(word) {
    const response = await fetch(`/check?word=${encodeURIComponent(word)}`, {
      headers: { Accept: "text/plain" }
    });
    if (!response.ok) throw new Error("Сервер не смог проверить слово");
    return (await response.text()).trim().toLowerCase() === "valid";
  }

  async function getStatuses(word) {
    const params = new URLSearchParams({ word, target: answer });
    const response = await fetch(`/api/guess?${params.toString()}`, {
      headers: { Accept: "application/json" }
    });
    if (!response.ok) throw new Error("Не удалось проверить буквы");
    const data = await response.json();
    if (!Array.isArray(data.status) || data.status.length !== 5) {
      throw new Error("Сервер вернул неожиданный ответ");
    }
    return data.status.map(status => {
      if (status === "GREEN") return "correct";
      if (status === "YELLOW") return "present";
      return "absent";
    });
  }

  async function submitGuess() {
    if (finished || busy) return;
    if (currentGuess.length !== 5) {
      showToast("Нужно ввести 5 букв");
      shakeRow();
      return;
    }

    const guess = currentGuess.toLowerCase();
    busy = true;
    try {
      const valid = await validateWord(guess);
      if (!valid) {
        showToast("Такого слова нет в словаре");
        shakeRow();
        busy = false;
        return;
      }

      const statuses = await getStatuses(guess);
      guesses.push({ word: guess, statuses });
      await revealRow(statuses);
      updateKeyboard(guess, statuses);
      currentRow++;
      currentGuess = "";

      if (guess === answer) {
        finished = true;
        attempts.textContent = `Угадано за ${currentRow} ${currentRow === 1 ? "попытку" : "попытки"}`;
        await sleep(450);
        showResult(true);
      } else if (currentRow === 6) {
        finished = true;
        attempts.textContent = "Попытки закончились";
        await sleep(450);
        showResult(false);
      } else {
        attempts.textContent = `Попытка ${currentRow + 1} из 6`;
      }
    } catch (error) {
      showToast(error.message || "Ошибка соединения с сервером", 2600);
    } finally {
      busy = false;
    }
  }

  function shakeRow() {
    for (let col = 0; col < 5; col++) {
      const tile = tileAt(currentRow, col);
      tile.classList.remove("shake");
      void tile.offsetWidth;
      tile.classList.add("shake");
    }
  }

  async function revealRow(statuses) {
    for (let col = 0; col < 5; col++) {
      const tile = tileAt(currentRow, col);
      tile.classList.add("flip");
      await sleep(90);
      tile.classList.remove("filled");
      tile.classList.add(statuses[col]);
      await sleep(65);
    }
    await sleep(220);
  }

  function updateKeyboard(word, statuses) {
    [...word].forEach((letter, index) => {
      const next = statuses[index];
      const current = keyStatus.get(letter);
      if (!current || keyRanks[next] > keyRanks[current]) keyStatus.set(letter, next);
    });
    keyboard.querySelectorAll(".key").forEach(key => {
      const status = keyStatus.get(key.dataset.key.toLowerCase());
      key.classList.remove("correct", "present", "absent");
      if (status) key.classList.add(status);
    });
  }

  function showResult(won) {
    document.getElementById("result-title").textContent = won ? "Есть! Ты угадал!" : "В следующий раз получится";
    document.getElementById("result-message").textContent = won
      ? `Ты нашёл слово за ${currentRow} ${currentRow === 1 ? "попытку" : "попытки"}.`
      : "Все шесть попыток использованы. Загаданное слово:";
    document.getElementById("result-word").textContent = answer;
    resultModal.showModal();
  }

  function newGame() {
    answer = WORDS[Math.floor(Math.random() * WORDS.length)];
    currentRow = 0;
    currentGuess = "";
    finished = false;
    busy = false;
    guesses.length = 0;
    keyStatus.clear();
    toast.classList.remove("visible");
    attempts.textContent = "Попытка 1 из 6";
    buildBoard();
    buildKeyboard();
    resultModal.close();
  }

  function handleKey(key) {
    if (key === "ENTER") submitGuess();
    else if (key === "BACKSPACE" || key === "⌫") removeLetter();
    else if (/^[a-z]$/i.test(key)) addLetter(key.toUpperCase());
  }

  document.addEventListener("keydown", event => {
    if (rulesModal.open || resultModal.open || event.ctrlKey || event.metaKey || event.altKey) return;
    if (event.key === "Enter") {
      event.preventDefault();
      handleKey("ENTER");
    } else if (event.key === "Backspace") {
      event.preventDefault();
      handleKey("BACKSPACE");
    } else if (/^[a-z]$/i.test(event.key)) {
      handleKey(event.key.toUpperCase());
    }
  });

  document.getElementById("help-button").addEventListener("click", () => rulesModal.showModal());
  document.getElementById("rules-button").addEventListener("click", () => rulesModal.showModal());
  document.getElementById("new-game-button").addEventListener("click", newGame);
  document.getElementById("play-again-button").addEventListener("click", newGame);
  document.querySelector(".modal-ok").addEventListener("click", () => rulesModal.close());

  buildBoard();
  buildKeyboard();
  newGame();
})();