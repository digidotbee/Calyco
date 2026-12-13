const about = document.querySelector('#company');
const openAbout = document.querySelector('#open-about');
if (typeof about.showModal === 'function') {
  openAbout.hidden = false;
  openAbout.addEventListener('click', () => about.showModal());
  about.addEventListener('click', event => {
    if (event.target === about) about.close();
  });
}

// Date and offset come from the Las Vegas time zone, including daylight saving time.
const time = document.querySelector('#local-time');
const hourHand = document.querySelector('#hour');
const minuteHand = document.querySelector('#minute');
const clock = new Intl.DateTimeFormat('en-US', {
  timeZone: 'America/Los_Angeles', hour: 'numeric', minute: '2-digit', hour12: true
});

let timer;
function setClock() {
  clearTimeout(timer);
  if (document.hidden) return;
  const now = new Date();
  const parts = Object.fromEntries(clock.formatToParts(now).map(part => [part.type, part.value]));
  const { hour, minute, dayPeriod } = parts;
  time.dateTime = now.toISOString();
  time.querySelector('span').textContent = hour + ':' + minute + ' ' + dayPeriod;
  hourHand.setAttribute('transform', 'rotate(' + (hour * 30 + minute * .5) + ' 10 10)');
  minuteHand.setAttribute('transform', 'rotate(' + minute * 6 + ' 10 10)');
  time.hidden = false;
  timer = setTimeout(setClock, 60030 - (now.getTime() % 60000));
}

setClock();
document.addEventListener('visibilitychange', setClock);
