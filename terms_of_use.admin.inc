<?php
/**
 * @file
 * Page callbacks for the Terms of Use module.
 */

/**
 * Menu callback; show settings form.
 *
 * @see terms_of_use_admin_settings_validate()
 */
function terms_of_use_admin_settings() {
  $config = config('terms_of_use.settings');
  $node_title = $config->get('terms_of_use_node_title');
  $node_id = $config->get('terms_of_use_node_id');
  if ($node_id && ($node = node_load($node_id))) {
    $node_title = $node->title;
  }
  $form['#config'] = 'terms_of_use.settings';

  // Adding the fieldset for node specification.
  $form['terms_of_use_text'] = array(
    '#type' => 'fieldset',
    '#title' => t('Source text'),
  );
  $form['terms_of_use_text']['terms_of_use_node_title'] = array(
    '#type' => 'textfield',
    '#title' => t('Title of content where Terms of Use are published'),
    '#default_value' => $node_title,
    '#autocomplete_path' => 'terms_of_use/autocomplete',
  );

  // Adding the fieldset for form specification.
  $form['terms_of_use_form'] = array(
    '#type' => 'fieldset',
    '#title' => t('Registration form display settings'),
  );
  $form['terms_of_use_form']['terms_of_use_fieldset_name'] = array(
    '#type' => 'textfield',
    '#title' => t('Label for the fieldset'),
    '#default_value' => $config->get('terms_of_use_fieldset_name'),
    '#description' => t('The text for the Terms of Use and the [x] checkbox are contained in a fieldset. Type here the title for that fieldset.'),
  );
  $form['terms_of_use_form']['terms_of_use_checkbox_label'] = array(
    '#type' => 'textfield',
    '#title' => t('Label for the checkbox'),
    '#default_value' => $config->get('terms_of_use_checkbox_label'),
    '#description' => t('The token @link is available to insert a link to the Terms. Examples include: <em>I agree with the @link.</em>, <em>I agree with these terms.</em>, or <em>I CERTIFY THAT I AM OVER THE AGE OF 18 YEARS OLD.</em> '),
  );

  $form = system_settings_form($form);
  $form['#submit'][] = 'terms_of_use_admin_settings_submit';

  return $form;
}

/**
 * Validate the terms_of_use_admin_settings form.
 *
 * @see terms_of_use_admin_settings()
 */
function terms_of_use_admin_settings_validate($form, &$form_state) {
  $title = trim($form_state['values']['terms_of_use_node_title']);
  if ($title === '') {
    form_set_error('terms_of_use_node_title', t('You must specify a node title.'));
    return;
  }

  $nid = db_select('node', 'n')
    ->fields('n', array('nid'))
    ->condition('n.title', db_like($title), 'LIKE')
    ->condition('n.status', 1)
    ->range(0, 1)
    ->addTag('node_access')
    ->execute()
    ->fetchField();

  if (!$nid) {
    form_set_error('terms_of_use_node_title', t('No post was published with this title.'));
  }
  else {
    $form_state['terms_of_use_node_id'] = $nid;
  }
}

/**
 * Submit handler for the Terms of Use settings form.
 */
function terms_of_use_admin_settings_submit($form, &$form_state) {
  $config = config('terms_of_use.settings');
  $config->set('terms_of_use_node_id', $form_state['terms_of_use_node_id']);
  $config->clear('terms_of_use_node_title');
  $config->save();
}

/**
 * Helper function for autocompletion.
 */
function terms_of_use_autocomplete($string = '') {
  $matches = array();
  if ($string != '') {
    $result = db_select('node', 'n')
      ->fields('n', array('nid', 'title'))
      ->condition('n.title', '%' . db_like($string) . '%', 'LIKE')
      ->condition('n.status', 1)
      ->range(0, 10)
      ->addTag('node_access')
      ->execute();

    foreach ($result as $node) {
      $matches[$node->title] = $node->title;
    }
  }

  backdrop_json_output($matches);
}
