/* thanx, version 1.2: every sentence of the online and offline flow, in one place. English; a sentence goes through LANG where it is shown, and stays English where a language doesn't have it yet. */
window.THANX_SAYS = {
  offline: 'Offline phone', online: 'Online phone', back: 'Back', next: 'Next', scan: 'Scan', done: 'Done', close: 'Close',
  start: { ask: 'Online or offline?', tells: 'One keeps your seed phrase,\nthe other pays and sends.', offline: 'Offline', online: 'Online' },
  is_offline: { head: 'This phone\nis offline.', go_on: 'Now choose Online\non your other phone.', has_net: 'It still has internet.\nTurn on airplane mode,\nthen choose Online\non your other phone.' },
  seed: { head: 'Your\nseed phrase', paper: 'It stays on paper only.', have: 'I have\none', create: 'Create\none', write: 'Write these words on paper', of: 'Words {a} to {b} of {n}', written: 'Written',
    which: 'Which is\nword {n}?', not_that: 'Not that one. Look at the words again.', type: 'Type word {n}', hint: 'word {n}', undo: 'Undo', so_far: '{n} so far', all_q: '{n} words.\nIs that all?', more: 'More', all: "That's\nall",
    not_yet: 'Not a seed phrase yet: check the words, or go on', not_one: 'These words are\nnot a seed phrase.', no_word: 'Not a word of a seed phrase' },
  wait: { offline: 'Continue on your\noffline phone.', online: 'Continue on your\nonline phone.', then: 'When it shows a code,\nscan it here.' },
  camera: "Scan the other phone's code",
  code: { address: 'Your address', payment: 'The payment', signed: 'The signed payment', to_online: ['Scan it with your', 'online phone'], to_offline: ['Scan it with your', 'offline phone'], then: 'Then tap anywhere' },
  sign: { to: 'to', fee: 'fee {fee}', hold: 'Hold\nto\nsign', not_ours: 'Not a payment\nfor this phone.', again: 'Scan\nagain' },
  finished: { head: 'Finished here.', paper: 'Your seed phrase\nis on paper.' },
  key: { not_one: 'Not the code of\nan offline phone.', no_bitcoin: 'This code has\nno Bitcoin in it.' },
  coins: { looking: 'Looking up\nyour coins', none: 'No coins\nhere yet', yours: 'Your address', copy: 'Copy', copied: 'Copied', code: 'As a code', again: 'Look\nagain', failed: "Couldn't look\nthem up.", tap_back: 'Tap to go back' },
  pay: { who: 'Who gets it?', have: 'You have {sum}', paste: 'Type', address: 'Bitcoin address', not_address: 'Not a Bitcoin address', how_much: 'How much?', of: 'of {sum}', all: 'All', making: 'Making the payment', signed: 'Signed.', sum_to: '{sum} to\n{to}', send: 'Send\nit', sending: 'Sending', sent: '{sum} sent', to: 'to {to}', not_signed: "Not this payment's\nsigned code." },
};
